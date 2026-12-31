#include "cIGZWin.h"
// cSC4WinSnapshotTaker_007BDD60::ShowSnapshotAlbum: opens the snapshot album window in the given parent (unless it is
// open already), shows the given file or the album of the current city, and returns the album or null.
class cIGZString
{
public:
	virtual void vfn_0x00_007BDD60();
};

class cRZString : public cIGZString
{
public:
	cRZString(const cIGZString &src);   // 0x0040AE00
	~cRZString();                       // 0x00414250
	char body[0x10];
};

class cSC4WinSnapshotAlbum_007BDD60
{
public:
	virtual void vfn_0x00_007BDD60();
	virtual unsigned long AddRef();                           // +0x04
	cSC4WinSnapshotAlbum_007BDD60();                                   // 0x007B8C70
	bool CreateSnapshotAlbumWindow(cIGZWin **window);         // 0x007BCE40
	bool SetCurrentFile(const cRZString &file, bool update);  // 0x007BA9D0
	bool GoToAlbumForCurrentCity(bool update);                // 0x007BDC90

	char pad_0x04[0x0c - 0x04];
	cIGZWin *mWindow;   // +0x0c
	char pad_0x10[0xcc - 0x10];
};

class cSC4WinSnapshotTaker_007BDD60
{
public:
	static cSC4WinSnapshotAlbum_007BDD60 *ShowSnapshotAlbum(bool show, bool modal, cIGZWin *parent, cIGZString *file);
};

#pragma code_seg(".text$007BDD60")
cSC4WinSnapshotAlbum_007BDD60 *cSC4WinSnapshotTaker_007BDD60::ShowSnapshotAlbum(bool show, bool modal, cIGZWin *parent, cIGZString *file)
{
	cSC4WinSnapshotAlbum_007BDD60 *album = 0;
	if (show && parent)
	{
		cIGZWin *existing = parent->GetChildWindowFromID(0xa8cd3ee);
		if (!existing)
		{
			album = new cSC4WinSnapshotAlbum_007BDD60;
			album->AddRef();
			cIGZWin *window;
			if (album->CreateSnapshotAlbumWindow(&existing))
			{
				window = existing;
				parent->ChildAdd(window);
				window->Release();
			}
			window = existing = album->mWindow;
			if (!window)
			{
				album->CreateSnapshotAlbumWindow(&existing);
				window = existing;
				if (window)
				{
					parent->ChildAdd(window);
					window->Release();
				}
			}
			if (window)
			{
				if (modal)
					window->ShowWindow();
				else
					window->HideWindow();
				window->PullToFront();
			}
			if (file)
			{
				cRZString fileName_007BDD60(*file);
				album->SetCurrentFile(fileName_007BDD60, true);
			}
			else
				album->GoToAlbumForCurrentCity(false);
		}
	}
	return album;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
