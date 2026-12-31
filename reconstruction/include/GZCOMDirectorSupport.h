#pragma once
// Declarations shared by the modules' COM directors (cRZCOMDllDirector
// subclasses): a way to declare a factory-created class known only by its size and by where its
// cIGZUnknown base sits.
#include "cRZCOMDllDirector.h"
#include "cIGZCOM.h"
#include "cIGZFramework.h"
#include "cIGZSystemService.h"
#include "cRZAutoRefCount.h"

cIGZFramework *RZGetFramework();  // 0x008793EC

static const uint32_t GZIID_cIGZSystemService = 0x287FB697;

template <int N> class cBasePadding
{
public:
	virtual void Unused00();
private:
	uint8_t data[N - 4];
};

template <> class cBasePadding<4>
{
public:
	virtual void Unused00();
};

// a class of the given size whose cIGZUnknown base is at the given offset
#define DECLARE_OPAQUE_CLASS_AT(name, size, offset) \
	class name : public cBasePadding<offset>, public cIGZUnknown \
	{ \
	public: \
		name(); \
		virtual bool QueryInterface(uint32_t iid, void **outPtr); \
		virtual uint32_t AddRef(); \
		virtual uint32_t Release(); \
	private: \
		uint8_t data[size - offset - 4]; \
	};

// a class of the given size whose cIGZUnknown base comes first
#define DECLARE_OPAQUE_CLASS(name, size) \
	class name : public cIGZUnknown \
	{ \
	public: \
		name(); \
		virtual bool QueryInterface(uint32_t iid, void **outPtr); \
		virtual uint32_t AddRef(); \
		virtual uint32_t Release(); \
	private: \
		uint8_t data[size - 4]; \
	};

// the same, for a class whose constructor takes one argument
#define DECLARE_OPAQUE_CLASS_ARG(name, size) \
	class name : public cIGZUnknown \
	{ \
	public: \
		name(uint32_t arg); \
		virtual bool QueryInterface(uint32_t iid, void **outPtr); \
		virtual uint32_t AddRef(); \
		virtual uint32_t Release(); \
	private: \
		uint8_t data[size - 4]; \
	};

// the same, for classes that have their own operator new
#define DECLARE_OPAQUE_CLASS_NEW(name, size) \
	class name : public cIGZUnknown \
	{ \
	public: \
		static void *operator new(size_t size); \
		name(); \
		virtual bool QueryInterface(uint32_t iid, void **outPtr); \
		virtual uint32_t AddRef(); \
		virtual uint32_t Release(); \
	private: \
		uint8_t data[size - 4]; \
	};

#define DECLARE_OPAQUE_CLASS_AT_NEW(name, size, offset) \
	class name : public cBasePadding<offset>, public cIGZUnknown \
	{ \
	public: \
		static void *operator new(size_t size); \
		name(); \
		virtual bool QueryInterface(uint32_t iid, void **outPtr); \
		virtual uint32_t AddRef(); \
		virtual uint32_t Release(); \
	private: \
		uint8_t data[size - offset - 4]; \
	};
