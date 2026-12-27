// flags: o1
// DirectSound driver: picks the device to open. With two records the second one if the first
// is the "Primary" entry, with more the first record that has no GUID or one whose first
// three fields are zero, otherwise record 0.
#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"

struct sGuid { uint32_t data1; uint16_t data2; uint16_t data3; uint8_t data4[8]; };

class cBrowserString
{
public:
	~cBrowserString();   // 0x00414250
	virtual void vfn_0x00();
	std::string text;      // +0x04
	uint32_t pad_0x10;       // +0x10
};

struct sDevRec       // 0x2C bytes
{
	sGuid *guid;
	cBrowserString description;  // +0x04
	cBrowserString module;       // +0x18
};

template <int N> struct SlotIdx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(SlotIdx<N>) = 0; };
template <> struct Fill<0> {};

struct V0 : public Fill<24>
{
	virtual void OpenDevice(uint32_t a, uint32_t b, uint32_t deviceIndex);   // slot 24
	void SelectDev(uint32_t a, uint32_t b);

	uint8_t pad_0x04[0x90];
	std::vector<sDevRec> devices;   // +0x94
};

#pragma code_seg(".text$00874F7C")
void V0::SelectDev(uint32_t a, uint32_t b)
{
	if (devices.size() == 1)
	{
		OpenDevice(a, b, 0);
		return;
	}
	if (devices.size() == 2)
	{
		if (_strnicmp(devices[0].description.text.c_str(), "Primary", 7) == 0)
		{
			OpenDevice(a, b, 1);
			return;
		}
		OpenDevice(a, b, 0);
		return;
	}
	uint32_t count = devices.size();
	for (uint32_t i = 0; i < count; i++)
	{
		const sGuid *guid = devices[i].guid;
		if (!guid || (guid->data1 == 0 && guid->data2 == 0 && guid->data3 == 0))
		{
			OpenDevice(a, b, i);
			return;
		}
	}
	OpenDevice(a, b, 0);
}

#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
