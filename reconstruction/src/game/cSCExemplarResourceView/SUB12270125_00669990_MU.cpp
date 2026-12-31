#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cIGZUnknownList.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
#include "cISCResExemplarCohort.h"
// cSCExemplarResourceView_00669990: replaces the properties of the editable copy of the shown resource by those of the original
// (interface and method names inferred from their use)

extern cIGZPersistResourceManager *gResourceManager_00669990;                   // 0x00B43CA8

// smart pointer that clears itself when it is destroyed (0x00669B6F)
class cSCExemplarResourceView_00669990
{
public:
	void revertResource();
	char pad_0x00[0xf0];
	cGZPersistResourceKey key;   // +0xf0
};

#pragma code_seg(".text$00669990")
void cSCExemplarResourceView_00669990::revertResource()
{
	cIGZPersistResourceManager *resources = gResourceManager_00669990;
	if (resources->TestForKey(key))
	{
		cIGZUnknownList *list;
		if (key.type == 0x05342861)
		{
			cISCResExemplarCohort *source = 0;
			cISCResExemplarCohort *copy = 0;
			bool loaded = resources->GetPrivateResource(key, 0x452160fb, (void **)&source, 0, 0);
			if (loaded)
				loaded = resources->GetResource(key, 0x452160fb, (void **)&copy, 0, 0);
			if (loaded)
			{
				copy->AsISCPropertyHolder()->RemoveAllProperties(0);
				copy->SetParent(source->GetParent(), 0);
				if (source->AsISCPropertyHolder()->GetPropertyList(&list))
				{
					for (int count = list->GetSize(); count > 0; --count)
					{
						cISCProperty *property;
						if (list->Pop_Front(0x452160ec, reinterpret_cast<void **>(&property)))
						{
							copy->AsISCPropertyHolder()->AddProperty(property, false);
							property->Release();
						}
					}
					list->Release();
				}
			}
			if (source)
			{
				source->Release();
				source = 0;
			}
			if (copy)
			{
				copy->Release();
				copy = 0;
			}
		}
		else
		{
			cISCResExemplar *source = 0;
			cISCResExemplar *copy = 0;
			bool loaded = resources->GetPrivateResource(key, 0xa52160f5, (void **)&source, 0, 0);
			if (loaded)
				loaded = resources->GetResource(key, 0xa52160f5, (void **)&copy, 0, 0);
			if (loaded)
			{
				copy->AsISCPropertyHolder()->RemoveAllProperties(0);
				copy->SetCohort(source->GetCohort(), 0);
				if (source->AsISCPropertyHolder()->GetPropertyList(&list))
				{
					for (int count = list->GetSize(); count > 0; --count)
					{
						cISCProperty *property;
						if (list->Pop_Front(0x452160ec, reinterpret_cast<void **>(&property)))
						{
							copy->AsISCPropertyHolder()->AddProperty(property, false);
							property->Release();
						}
					}
					list->Release();
				}
			}
			if (source)
			{
				source->Release();
				source = 0;
			}
			if (copy)
			{
				copy->Release();
				copy = 0;
			}
		}
	}
}
#pragma code_seg()



// submitted: noratheexplora; model Claude Opus 5.6
