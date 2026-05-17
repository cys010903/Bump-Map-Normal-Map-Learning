
// 20201374P6View.h: CMy20201374P6View 클래스의 인터페이스
//

#pragma once


class CMy20201374P6View : public CView
{
protected: // serialization에서만 만들어집니다.
	CMy20201374P6View() noexcept;
	DECLARE_DYNCREATE(CMy20201374P6View)

// 특성입니다.
public:
	CMy20201374P6Doc* GetDocument() const;

// 작업입니다.
public:

// 재정의입니다.
public:
	virtual void OnDraw(CDC* pDC);  // 이 뷰를 그리기 위해 재정의되었습니다.
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:

// 구현입니다.
public:
	virtual ~CMy20201374P6View();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 생성된 메시지 맵 함수
protected:
	DECLARE_MESSAGE_MAP()
public:
	HGLRC m_hRC;
	CDC* m_pDC;
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	bool InitializeOpenGL();
	bool SetupPixelFormat();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	void RenderScene();
	GLfloat m_fRotX;
	GLfloat m_fRotY;
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	CPoint m_ptMouseDown;
	bool m_bRotate;
	bool m_bZoom;
	GLfloat m_fTransZ;
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	
	GLuint TextureLoad(const char* filename);
	GLuint m_nTexture[3];
	GLuint m_quadVAO;
	GLuint m_quadVBO;
	GLuint m_quadEBO;


	// 내가 구현하는 부분
	GLuint shaderProgram;
	afx_msg void EnableConsole();
	//뷰 포인트와 라이트 포인트 정의
	glm::vec3 lightPos;
	glm::vec3 viewPos;

	std::vector<float> vertices;          // 정점 데이터를 저장하는 동적 배열
	std::vector<unsigned int> indices;   // 인덱스 데이터를 저장하는 동적 배열

	afx_msg void ClearScreen();
	afx_msg void SetLighting();

	bool m_bLightSwith;
	bool m_bBumpOff;
	bool m_bBumpOn;
	bool m_bNormalOn;
	bool m_bNormalOff;
	afx_msg void OnBumpOff();
	afx_msg void OnBumpOn();

	// 셰이더 초기화 함수
	afx_msg GLuint LoadShaders(const char* vertex_file_path, const char* fragment_file_path);
	afx_msg std::string ReadShaderFile(const char* file_path);
	afx_msg GLuint CompileShader(GLenum shader_type, const std::string& shader_code);
	afx_msg void CheckProgramLinking(GLuint program);
	afx_msg void CheckShaderCompilation(GLuint shader);

	afx_msg void OnLightingOnoff();
	afx_msg void OnNormalOff();
	afx_msg void OnNormalOn();
	afx_msg void CalculateAverageColor();
	void SetupQuadGeometry();
};

#ifndef _DEBUG  // 20201374P6View.cpp의 디버그 버전
inline CMy20201374P6Doc* CMy20201374P6View::GetDocument() const
   { return reinterpret_cast<CMy20201374P6Doc*>(m_pDocument); }
#endif

