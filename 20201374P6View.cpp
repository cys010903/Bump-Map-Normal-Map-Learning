
// 20201374P6View.cpp: CMy20201374P6View 클래스의 구현
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS는 미리 보기, 축소판 그림 및 검색 필터 처리기를 구현하는 ATL 프로젝트에서 정의할 수 있으며
// 해당 프로젝트와 문서 코드를 공유하도록 해 줍니다.
#ifndef SHARED_HANDLERS
#include "20201374P6.h"
#endif

#include "20201374P6Doc.h"
#include "20201374P6View.h"
#include <math.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h" 


#define M_PI 3.14159

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMy20201374P6View

IMPLEMENT_DYNCREATE(CMy20201374P6View, CView)

BEGIN_MESSAGE_MAP(CMy20201374P6View, CView)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_COMMAND(ID_BUMP_OFF, &CMy20201374P6View::OnBumpOff)
	ON_COMMAND(ID_BUMP_ON, &CMy20201374P6View::OnBumpOn)
	ON_COMMAND(ID_LIGHTING_ONOFF, &CMy20201374P6View::OnLightingOnoff)
	ON_COMMAND(ID_NORMAL_OFF, &CMy20201374P6View::OnNormalOff)
	ON_COMMAND(ID_NORMAL_ON, &CMy20201374P6View::OnNormalOn)
END_MESSAGE_MAP()

// CMy20201374P6View 생성/소멸

CMy20201374P6View::CMy20201374P6View() noexcept
{
	// TODO: 여기에 생성 코드를 추가합니다.
	m_fRotX = 0.0f;
	m_fRotY = 0.0f;
	m_ptMouseDown = 0.0f;
	m_bRotate = FALSE;
	m_bZoom = FALSE;
	m_fTransZ = -7.0f;
	m_hRC = 0;
	m_pDC = nullptr;


	//범프맵 용 초기화 변수
	m_bBumpOff = TRUE;
	m_bBumpOn = FALSE;
	m_bNormalOff = FALSE;
	m_bNormalOn = FALSE;

	m_bLightSwith = FALSE;
	m_quadVAO = 0;
	m_quadVBO = 0;
	m_quadEBO = 0;
	shaderProgram = 0;
}

CMy20201374P6View::~CMy20201374P6View()
{
	if (::wglGetCurrentContext() == m_hRC || (::wglMakeCurrent(m_pDC ? m_pDC->GetSafeHdc() : nullptr, m_hRC) == TRUE))
	{
		if (m_quadEBO != 0)
			glDeleteBuffers(1, &m_quadEBO);
		if (m_quadVBO != 0)
			glDeleteBuffers(1, &m_quadVBO);
		if (m_quadVAO != 0)
			glDeleteVertexArrays(1, &m_quadVAO);
		if (shaderProgram != 0)
			glDeleteProgram(shaderProgram);
	}

	if (m_hRC != 0)
	{
		::wglMakeCurrent(nullptr, nullptr);
		::wglDeleteContext(m_hRC);
		m_hRC = 0;
	}
	if (m_pDC != nullptr)
	{
		delete m_pDC;
		m_pDC = nullptr;
	}
}

BOOL CMy20201374P6View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	//  Window 클래스 또는 스타일을 수정합니다.

	cs.style |= WS_CLIPSIBLINGS | WS_CLIPCHILDREN;

	return CView::PreCreateWindow(cs);
}

// CMy20201374P6View 그리기
void CMy20201374P6View::OnDraw(CDC* /*pDC*/)
{
	CMy20201374P6Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;
	//버퍼를 초기화
	::glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	//그림을 그린다.
	RenderScene();
	//랜더링 파이프 라인을 열어 실행 시킨다.
	::glFinish();
	// 더블 버퍼링을 사용하여 앞 버퍼와 뒤 버퍼의 내용을 바꾼다.
	::SwapBuffers(m_pDC->GetSafeHdc());
}

// CMy20201374P6View 진단
#ifdef _DEBUG
void CMy20201374P6View::AssertValid() const
{
	CView::AssertValid();
}

void CMy20201374P6View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CMy20201374P6Doc* CMy20201374P6View::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CMy20201374P6Doc)));
	return (CMy20201374P6Doc*)m_pDocument;
}
#endif //_DEBUG

int CMy20201374P6View::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	InitializeOpenGL();
	return 0;
}


bool CMy20201374P6View::InitializeOpenGL()
{
	m_pDC = new CClientDC(this);
	//DC생성 실패 시 메시지 출력
	if (m_pDC == NULL)
	{
		MessageBox(_T("Error Obtaining DC"));
		return FALSE;
	}
	//픽셀 포맷을 생성
	if (!SetupPixelFormat())
	{
		return FALSE;
	}
	m_hRC = ::wglCreateContext(m_pDC->GetSafeHdc());
	//RC생성 실패 시 메시지 출력
	if (m_hRC == 0)
	{
		MessageBox(_T("Error Creating RC"));
		return FALSE;
	}
	// 생성된 RC를 현재 렌더링 컨텍스트로 지정 
	if (::wglMakeCurrent(m_pDC->GetSafeHdc(), m_hRC) == FALSE)
	{
		MessageBox(_T("Error making RC Current"));
		return FALSE;
	}
	EnableConsole(); // 콘솔 활성화
	std::cout << "OpenGL 초기화 중..." << std::endl;

	glewInit();

	const char* version = (const char*)glGetString(GL_VERSION);
	std::cout << "OpenGL Version: " << version << std::endl;

	//glClearColor()함수를 사용하여 바탕색을 검정으로 설정
	::glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	//깊이 버퍼 초기화
	::glClearDepth(1.0f);
	//깊이 검사를 하도록 설정
	::glEnable(GL_DEPTH_TEST);

	//텍스처 로드
	glGenTextures(3, m_nTexture);
	m_nTexture[0] = TextureLoad("TCom_Wall_Stone3_2x2_512_albedo.bmp");
	m_nTexture[1] = TextureLoad("TCom_Wall_Stone3_2x2_512_height.bmp");
	m_nTexture[2] = TextureLoad("TCom_Wall_Stone3_2x2_512_normal.bmp");
	shaderProgram = LoadShaders("vertex_textured.glsl", "fragment_textured.glsl");
	SetupQuadGeometry();
	return TRUE;
}


bool CMy20201374P6View::SetupPixelFormat()
{
	static PIXELFORMATDESCRIPTOR pfd =
	{
		   sizeof(PIXELFORMATDESCRIPTOR),  	// 구조체의 크기
		   1,                               // 버전넘버
		   PFD_DRAW_TO_WINDOW |             // 윈도우에 그린다.
		   PFD_SUPPORT_OPENGL |             // OpenGL 을 사용한다
		   PFD_DOUBLEBUFFER,		    	// 더블버퍼링 사용
		   PFD_TYPE_RGBA,
		   24,                            	// 24비트 컬러사용
		   0, 0, 0, 0, 0, 0,            	// 컬러비트 무시
		   0,                              	// 알파버퍼 사용 안 함
		   0,                              	// 시프트 비트 무시
		   0,                              	// 누적버퍼 사용 안 함
		   0, 0, 0, 0,                   	// 누적비트 사용 안 함
		   16,                            	// 16비트 깊이 버퍼
		   0,                              	// 스텐실 버퍼 사용 안 함
		   0,                              	// 보조버퍼 사용 안 함
		   PFD_MAIN_PLANE,     				// 메인 레이어
		   0,                             	// reserved
		   0, 0, 0                       	// 레이어 마스크 사용 안 함

	};
	//시스템이 지원하는 가장 근접한 픽셀 포맷을 구한다.
	int m_nPixelFormat = ::ChoosePixelFormat(m_pDC->GetSafeHdc(), &pfd);
	if (m_nPixelFormat == 0)
	{
		return FALSE;
	}

	//얻은 픽셀 포맷을 지정된 디바이스 컨텍스트의 픽셀 포맷으로 설정한다.
	if (::SetPixelFormat(m_pDC->GetSafeHdc(), m_nPixelFormat, &pfd) == FALSE)
	{
		return FALSE;
	}

	return TRUE;
}


void CMy20201374P6View::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here
	GLdouble aspect_ratio; 		//종횡비 변수	
	if (0 >= cx || 0 >= cy)
	{
		return;
	}

	//뷰포트설정(윈도우화면 전체를 사용한다)
	::glViewport(0, 0, cx, cy);
	//화면의 크기비율을 유지하기위해 종횡비 계산
	aspect_ratio = (GLdouble)cx / (GLdouble)cy;

	// 좌표계 초기화
	::glMatrixMode(GL_PROJECTION);
	::glLoadIdentity();

	// 투시투영으로 설정한다.
	::gluPerspective(45.0f, aspect_ratio, 0.01f, 200.0f);

	//모델 관측행렬 초기화
	::glMatrixMode(GL_MODELVIEW);
	::glLoadIdentity();
}

void CMy20201374P6View::RenderScene()
{
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	if (shaderProgram == 0 || m_quadVAO == 0)
		return;

	GLuint textureToShow = m_nTexture[0];

	glm::mat4 model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(0.0f, 0.0f, m_fTransZ));
	model = glm::rotate(model, glm::radians(m_fRotX), glm::vec3(1.0f, 0.0f, 0.0f));
	model = glm::rotate(model, glm::radians(m_fRotY), glm::vec3(0.0f, 1.0f, 0.0f));

	CRect rect;
	GetClientRect(&rect);
	float aspect = (rect.Height() > 0) ? static_cast<float>(rect.Width()) / static_cast<float>(rect.Height()) : 1.0f;
	glm::mat4 view = glm::mat4(1.0f);
	glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.01f, 200.0f);
	lightPos = glm::vec3(2.5f, 2.0f, 4.0f);
	viewPos = glm::vec3(0.0f, 0.0f, 0.0f);

	glUseProgram(shaderProgram);
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
	glUniform3fv(glGetUniformLocation(shaderProgram, "lightPos"), 1, glm::value_ptr(lightPos));
	glUniform3fv(glGetUniformLocation(shaderProgram, "viewPos"), 1, glm::value_ptr(viewPos));
	glUniform1i(glGetUniformLocation(shaderProgram, "lightingEnabled"), m_bLightSwith ? 1 : 0);
	glUniform1i(glGetUniformLocation(shaderProgram, "useNormalMap"), m_bNormalOn ? 1 : 0);
	glUniform1i(glGetUniformLocation(shaderProgram, "useBumpMap"), m_bBumpOn ? 1 : 0);
	glUniform1f(glGetUniformLocation(shaderProgram, "heightScale"), 8.0f);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, textureToShow);
	glUniform1i(glGetUniformLocation(shaderProgram, "diffuseMap"), 0);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, m_nTexture[2]);
	glUniform1i(glGetUniformLocation(shaderProgram, "normalMap"), 1);
	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, m_nTexture[1]);
	glUniform1i(glGetUniformLocation(shaderProgram, "heightMap"), 2);

	glBindVertexArray(m_quadVAO);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
	glBindVertexArray(0);
	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, 0);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, 0);
	glActiveTexture(GL_TEXTURE0);
	glUseProgram(0);
}

void CMy20201374P6View::OnLightingOnoff()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_bLightSwith = !m_bLightSwith;
	RedrawWindow();
}

void CMy20201374P6View::SetLighting() {
	glEnable(GL_LIGHTING);  // OpenGL 조명 시스템 활성화
	glEnable(GL_LIGHT0);    // 첫 번째 광원 활성화

	// 광원 속성 정의
	GLfloat lightAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };  // 환경광
	GLfloat lightDiffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };  // 확산광
	GLfloat lightSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // 반사광

	// 광원의 위치 설정
	GLfloat lightPosition[] = { 0.75f, 0.75f, 2.0f, 1.0f };

	// 광원 속성을 OpenGL에 적용
	glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);
	glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);

	// 물체의 재질 속성 정의
	GLfloat mat_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // 물체 반사광 속성
	GLfloat mat_shininess[] = { 50.0f };                // 광택 정도 (값이 클수록 광택 강함)

	// 재질 속성을 OpenGL에 적용
	glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
	glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

void CMy20201374P6View::ClearScreen() {
	glDisable(GL_CULL_FACE);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHT0);
	glDisable(GL_LIGHTING);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, 0); // 바인딩 해제
	glDisable(GL_TEXTURE_2D);       // 텍스처 2D 비활성화

	// GL_TEXTURE1 텍스처 유닛 비활성화
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, 0); // 바인딩 해제
	glDisable(GL_TEXTURE_2D);       // 텍스처 2D 비활성화

	// 텍스처 유닛을 기본값으로 되돌림 (선택 사항)
	glActiveTexture(GL_TEXTURE0);
}

//셰이더초기화
GLuint CMy20201374P6View::LoadShaders(const char* vertex_file_path, const char* fragment_file_path)
{
	// 1. 쉐이더 소스 코드 읽기
	std::string vertex_code = ReadShaderFile(vertex_file_path);
	std::string fragment_code = ReadShaderFile(fragment_file_path);

	// 2. 쉐이더 컴파일
	GLuint vertex_shader = CompileShader(GL_VERTEX_SHADER, vertex_code);
	GLuint fragment_shader = CompileShader(GL_FRAGMENT_SHADER, fragment_code);

	// 3. 쉐이더 프로그램 생성
	GLuint shader_program = glCreateProgram();
	glAttachShader(shader_program, vertex_shader);
	glAttachShader(shader_program, fragment_shader);
	glLinkProgram(shader_program);

	// 4. 링크 오류 확인
	CheckProgramLinking(shader_program);

	// 5. 쉐이더 컴파일 후 삭제
	glDeleteShader(vertex_shader);
	glDeleteShader(fragment_shader);

	return shader_program;
}

// 파일로부터 쉐이더 소스 코드 읽기
std::string CMy20201374P6View::ReadShaderFile(const char* file_path)
{
	std::ifstream file(file_path);
	std::stringstream buffer;
	buffer << file.rdbuf();
	return buffer.str();
}

// 쉐이더 컴파일 함수
GLuint CMy20201374P6View::CompileShader(GLenum shader_type, const std::string& shader_code)
{
	GLuint shader = glCreateShader(shader_type);
	const char* code_cstr = shader_code.c_str();
	glShaderSource(shader, 1, &code_cstr, nullptr);
	glCompileShader(shader);

	// 컴파일 오류 확인
	CheckShaderCompilation(shader);

	return shader;
}

// 쉐이더 컴파일 오류 확인 함수
void CMy20201374P6View::CheckShaderCompilation(GLuint shader)
{
	GLint success;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		GLint log_length;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_length);
		char* info_log = new char[log_length];
		glGetShaderInfoLog(shader, log_length, &log_length, info_log);
		std::cerr << "ERROR::SHADER::COMPILATION_FAILED\n" << info_log << std::endl;
		delete[] info_log;
	}
}

// 쉐이더 프로그램 링크 오류 확인
void CMy20201374P6View::CheckProgramLinking(GLuint program)
{
	GLint success;
	glGetProgramiv(program, GL_LINK_STATUS, &success);

	if (!success)
	{
		GLint log_length;
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &log_length);
		char* info_log = new char[log_length];
		glGetProgramInfoLog(program, log_length, &log_length, info_log);
		std::cerr << "ERROR::PROGRAM::LINKING_FAILED\n" << info_log << std::endl;
		delete[] info_log;
	}
}

void CMy20201374P6View::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nChar == VK_UP) 	    // 위쪽 화살표를 누르면 X축 위쪽 방향으로 회전
		m_fRotX -= 5.0f;
	if (nChar == VK_DOWN)    // 아래쪽 화살표를 누르면 X축 아래쪽 방향으로 회전
		m_fRotX += 5.0f;
	if (nChar == VK_LEFT) 	    // 왼쪽 화살표를 누르면 Y축 왼쪽 방향으로 회전
		m_fRotY -= 5.0f;
	if (nChar == VK_RIGHT)    // 오른쪽 화살표를 누르면 Y축 오른쪽 방향으로 회전
		m_fRotY += 5.0f;
	RedrawWindow();

	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CMy20201374P6View::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_bRotate = TRUE;
	m_bZoom = FALSE;
	m_ptMouseDown = point;
	SetCapture();

	HCURSOR hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_ROTATE);
	SetCursor(hCursor);

	CRect rectClient;
	GetClientRect(&rectClient);
	ClientToScreen(&rectClient);
	::ClipCursor(&rectClient);


	CView::OnLButtonDown(nFlags, point);
}

void CMy20201374P6View::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_ptMouseDown = CPoint(0, 0);
	ReleaseCapture();
	::ClipCursor(NULL);

	CView::OnLButtonUp(nFlags, point);
}

void CMy20201374P6View::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_bRotate = FALSE;
	m_bZoom = TRUE;
	m_ptMouseDown = point;
	SetCapture();

	HCURSOR hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_ZOOM);
	SetCursor(hCursor);

	CRect rectClient;
	GetClientRect(&rectClient);
	ClientToScreen(&rectClient);
	::ClipCursor(&rectClient);

	CView::OnRButtonDown(nFlags, point);
}

void CMy20201374P6View::OnRButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_ptMouseDown = CPoint(0, 0);
	ReleaseCapture();
	::ClipCursor(NULL);

	CView::OnRButtonUp(nFlags, point);
}

void CMy20201374P6View::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (m_bRotate)
	{
		if (GetCapture() == this)
		{
			m_fRotX += (point.y - m_ptMouseDown.y) / 3.6;
			m_fRotY += (point.x - m_ptMouseDown.x) / 3.6;
		}
	}
	if (m_bZoom)
	{
		if (GetCapture() == this)
		{
			m_fTransZ += (point.y - m_ptMouseDown.y);
		}
	}
	m_ptMouseDown = point;
	InvalidateRect(NULL, FALSE);

	CView::OnMouseMove(nFlags, point);
}

BOOL CMy20201374P6View::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	return true;
}

GLuint CMy20201374P6View::TextureLoad(const char* filename)
{
	GLuint textureID;
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);

	// 이미지 로드 (stb_image 사용)
	int width, height, channels;
	unsigned char* image = stbi_load(filename, &width, &height, &channels, 0);  // 이미지 로드

	if (image) {
		// 텍스처로 설정
		GLenum format = (channels == 3) ? GL_RGB : GL_RGBA;  // 채널에 따라 포맷 결정
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, image);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		// 이미지 로드 후 메모리 해제
		stbi_image_free(image);
	}
	else {
		std::cerr << "Failed to load texture" << std::endl;
	}

	return textureID;
}

void CMy20201374P6View::SetupQuadGeometry()
{
	const float quadVertices[] = {
		-2.0f, -2.0f, 0.0f, 0.0f, 0.0f,
		 2.0f, -2.0f, 0.0f, 1.0f, 0.0f,
		 2.0f,  2.0f, 0.0f, 1.0f, 1.0f,
		-2.0f,  2.0f, 0.0f, 0.0f, 1.0f,
	};
	const unsigned int quadIndices[] = {
		0, 1, 2,
		2, 3, 0,
	};

	glGenVertexArrays(1, &m_quadVAO);
	glGenBuffers(1, &m_quadVBO);
	glGenBuffers(1, &m_quadEBO);

	glBindVertexArray(m_quadVAO);

	glBindBuffer(GL_ARRAY_BUFFER, m_quadVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_quadEBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(quadIndices), quadIndices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<void*>(0));
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);
}

void CMy20201374P6View::OnBumpOff()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_bBumpOff = TRUE;
	m_bBumpOn = FALSE;
	m_bNormalOff = FALSE;
	m_bNormalOn = FALSE;
	RedrawWindow();
}

void CMy20201374P6View::OnBumpOn()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_bBumpOff = FALSE;
	m_bBumpOn = TRUE;
	m_bNormalOff = FALSE;
	m_bNormalOn = FALSE;
	RedrawWindow();
}


void CMy20201374P6View::OnNormalOff()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_bBumpOff = FALSE;
	m_bBumpOn = FALSE;
	m_bNormalOff = TRUE;
	m_bNormalOn = FALSE;
	RedrawWindow();
}

void CMy20201374P6View::OnNormalOn()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_bBumpOff = FALSE;
	m_bBumpOn = FALSE;
	m_bNormalOff = FALSE;
	m_bNormalOn = TRUE;
	RedrawWindow();
}

void CMy20201374P6View::EnableConsole() {
	AllocConsole(); // 콘솔 창 할당
	FILE* fp;
	freopen_s(&fp, "CONOUT$", "w", stdout); // std::cout 사용 가능
	freopen_s(&fp, "CONIN$", "r", stdin);  // std::cin 사용 가능
}

void CMy20201374P6View::CalculateAverageColor() {
	// OpenGL의 프레임버퍼에서 색상 데이터를 읽어옴
	int width = 512;  // 가정: 화면 해상도 (필요에 따라 변경)
	int height = 512; // 가정: 화면 해상도 (필요에 따라 변경)

	// 프레임버퍼에서 픽셀 데이터를 읽어옵니다
	std::vector<GLubyte> pixels(3 * width * height); // RGB 3채널, 각 픽셀당 3 바이트
	glReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

	// 색상 합산
	int totalR = 0, totalG = 0, totalB = 0;
	for (int i = 0; i < width * height; ++i) {
		totalR += pixels[3 * i + 0]; // R 채널
		totalG += pixels[3 * i + 1]; // G 채널
		totalB += pixels[3 * i + 2]; // B 채널
	}

	// 평균 색상 계산
	int pixelCount = width * height;
	float avgR = totalR / (float)pixelCount;
	float avgG = totalG / (float)pixelCount;
	float avgB = totalB / (float)pixelCount;

	// 평균 색상을 출력 (콘솔)
	std::cout << "Average Color: "
		<< "R: " << avgR << ", "
		<< "G: " << avgG << ", "
		<< "B: " << avgB << std::endl;
}
