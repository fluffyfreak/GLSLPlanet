// Copyright � 2008-2012 Pioneer Developers. See AUTHORS.txt for details
// Licensed under the terms of the GPL v3. See licenses/GPL-3.txt

#ifndef __glvbo_h__
#define __glvbo_h__

// Include GLEE to get definitions for GLuint and GLenum... yes Andy you should do this cleaner!
#ifdef WIN32
#include "glew.h"
#else
#include "GL/glew.h"
#endif //WIN32

class GLVbo
{
private:
	void Init(const int nElements, const void *pVertexBuf, const void *pNormalBuf=nullptr, const void *pUVBuf=nullptr, GLenum nUsage=GL_STATIC_DRAW);	// Or GL_DYNAMIC_DRAW
	void Cleanup();

protected:
	GLuint mVAO;
	GLuint mVertObjId;
	GLuint mNormObjId;
	GLuint mUVObjId;

public:
	GLVbo(const int nElements, const void *pVertexBuf, const void *pNormalBuf=nullptr, const void *pUVBuf=nullptr, GLenum nUsage=GL_STATIC_DRAW);	// Or GL_DYNAMIC_DRAW
	~GLVbo();

	void Bind() const;
	void Release() const;
};

#endif // __glvbo_h__
