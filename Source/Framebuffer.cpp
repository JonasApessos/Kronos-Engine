#include "Framebuffer.h"


Framebuffer::Framebuffer(
	EFramebufferOp IN_eFrameBufferOp,
	EFramebufferAttach IN_eFramebufferAttach,
	EFramebufferTex IN_eFramebufferTex,
	Texture* IN_pTexture,
	int32 IN_iLevel) :
	eFramebufferOp(IN_eFrameBufferOp),
	eFramebufferAttach(IN_eFramebufferAttach),
	eFramebufferTex(IN_eFramebufferTex),
	iLevel(IN_iLevel),
	pTexture(IN_pTexture)
{
	CreateBuffer();
}

Framebuffer::Framebuffer(Framebuffer const& IN_rFramebuffer) :
	iFrameBufferID(IN_rFramebuffer.iFrameBufferID),
	eFramebufferOp(IN_rFramebuffer.eFramebufferOp),
	eFramebufferAttach(IN_rFramebuffer.eFramebufferAttach),
	eFramebufferTex(IN_rFramebuffer.eFramebufferTex),
	iLevel(IN_rFramebuffer.iLevel)
{
	if (pTexture != nullptr)
		delete pTexture;

	pTexture = new Texture(*IN_rFramebuffer.pTexture);
}

Framebuffer::Framebuffer(Framebuffer&& IN_rFramebuffer) noexcept :
	eFramebufferOp(IN_rFramebuffer.eFramebufferOp),
	eFramebufferAttach(IN_rFramebuffer.eFramebufferAttach),
	eFramebufferTex(IN_rFramebuffer.eFramebufferTex),
	iLevel(IN_rFramebuffer.iLevel)
{
	pTexture = IN_rFramebuffer.pTexture;

	IN_rFramebuffer.pTexture = nullptr;
}

Framebuffer& Framebuffer::operator=(Framebuffer&& IN_rFramebuffer) noexcept
{
	if (this != &IN_rFramebuffer)
	{
		if(pTexture != nullptr)
			delete pTexture;

		iFrameBufferID = IN_rFramebuffer.iFrameBufferID;
		eFramebufferOp = IN_rFramebuffer.eFramebufferOp;
		eFramebufferAttach = IN_rFramebuffer.eFramebufferAttach;
		eFramebufferTex = IN_rFramebuffer.eFramebufferTex;
		iLevel = IN_rFramebuffer.iLevel;

		pTexture = IN_rFramebuffer.pTexture;
		IN_rFramebuffer.pTexture = nullptr;
	}

	return *this;
}

Framebuffer::~Framebuffer()
{
	Destroy();
}

void Framebuffer::Destroy()
{
	glDeleteFramebuffers(1, &iFrameBufferID);

	if (pTexture != nullptr)
	{
		delete pTexture;

		pTexture = nullptr;
	}
}

void Framebuffer::RecreateBuffer()
{
	if (iFrameBufferID)
	{
		glDeleteFramebuffers(1, &iFrameBufferID);

		CreateBuffer();
	}
	else
	{
		rLog.WriteAndDisplay("buffer id not detected at recreation, attempting to create buffer anyway.", ELogSeverity::K_LOG_SEVERITY_WARNING);

		CreateBuffer();
	}
}

void Framebuffer::CheckFramebufferState()
{
	GLenum eStatusCode = glCheckNamedFramebufferStatus(iFrameBufferID, static_cast<GLenum>(eFramebufferOp));

	switch (eStatusCode)
	{
	case static_cast<GLenum>(EFramebufferStatus::K_FRAMEBUFFER_STATUS_COMPLETE):
			rLog.WriteAndDisplay("Framebuffer creation complete", ELogSeverity::K_LOG_SEVERITY_INFO);
		break;

	case static_cast<GLenum>(EFramebufferStatus::K_FRAMEBUFFER_STATUS_INCOMPLETE_ATTACHMENT):
			rLog.WriteAndDisplay("Framebuffer attachment points incomplete", ELogSeverity::K_LOG_SEVERITY_ERROR);
		break;

	case static_cast<GLenum>(EFramebufferStatus::K_FRAMEBUFFER_STATUS_INCOMPLETE_DRAW_BUFFER):
			rLog.WriteAndDisplay("Framebuffer draw buffer incomplete", ELogSeverity::K_LOG_SEVERITY_ERROR);
		break;

	case static_cast<GLenum>(EFramebufferStatus::K_FRAMEBUFFER_STATUS_INCOMPLETE_LAYER_TARGETS):
			rLog.WriteAndDisplay("Framebuffer layer targets incomplete", ELogSeverity::K_LOG_SEVERITY_ERROR);
		break;

	case static_cast<GLenum>(EFramebufferStatus::K_FRAMEBUFFER_STATUS_INCOMPLETE_MISSING_ATTACHMENT):
			rLog.WriteAndDisplay("framebuffer no image detected, you need at least one image assigned to you framebuffer", ELogSeverity::K_LOG_SEVERITY_ERROR);
		break;

	case static_cast<GLenum>(EFramebufferStatus::K_FRAMEBUFFER_STATUS_INCOMPLETE_MULTISAMPLE):
			rLog.WriteAndDisplay("framebuffer GL_TEXTURE_FIXED_SAMPLE_LOCATION not the same on all textures or populated collor attachments not the same from textures target", ELogSeverity::K_LOG_SEVERITY_ERROR);
		break;

	case static_cast<GLenum>(EFramebufferStatus::K_FRAMEBUFFER_STATUS_INCOMPLETE_READ_BUFFER):
			rLog.WriteAndDisplay("framebuffer GL_READ_BUFFER is not GL_NONE and GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE is GL_NONE for color attachment point named by GL_READ_BUFFER", ELogSeverity::K_LOG_SEVERITY_ERROR);
		break;

	case static_cast<GLenum>(EFramebufferStatus::K_FRAMEBUFFER_STATUS_UNDEFINED):
			rLog.WriteAndDisplay("specified default framebuffer does not exists", ELogSeverity::K_LOG_SEVERITY_ERROR);
		break;

	case static_cast<GLenum>(EFramebufferStatus::K_FRAMEBUFFER_STATUS_UNSUPPORTED):
			rLog.WriteAndDisplay("combination of internal format and attached image violates implementation-dependent set of restrictions", ELogSeverity::K_LOG_SEVERITY_ERROR);
		break;

	default:
			rLog.WriteAndDisplay("Unknown error", ELogSeverity::K_LOG_SEVERITY_ERROR);
		break;
	}
}

void Framebuffer::CreateBuffer()
{
	if (pTexture != nullptr)
	{
		glGenFramebuffers(1, &iFrameBufferID);

		glBindFramebuffer(static_cast<GLenum>(eFramebufferOp), iFrameBufferID);

		glFramebufferTexture2D(
		    static_cast<GLenum>(eFramebufferOp),
			static_cast<GLenum>(eFramebufferAttach),
			static_cast<GLenum>(eFramebufferTex),
			iFrameBufferID,
			iLevel);

		DisplayAllGLError();

		CheckFramebufferState();

		glBindFramebuffer(static_cast<GLenum>(eFramebufferOp), 0);

	}
	else
		rLog.WriteAndDisplay("Texture object returned null, abording Buffer creation");
}
