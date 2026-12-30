#include <deque>
#include <algorithm>
// cSC4LotDeveloper::DoMessage (cIGZMessageTarget2 slot 3; `this` is the
// message-target subobject at +4 of the developer).
struct cIGZUnknown {
  virtual bool QueryInterface(unsigned int iid, void** out);
  virtual unsigned int AddRef();
  virtual unsigned int Release();
};
struct cIGZMessage2 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual unsigned int GetType();
  virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
  virtual int GetData1();
  virtual void* GetVoid1();
  virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
  virtual int GetData2();
  virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
  virtual unsigned int GetData3();
  virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
  virtual int GetData4();
  virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
  virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
  virtual cIGZUnknown* GetIGZUnknown();
};
class cRZMessage2Standard {
public:
  static void* operator new(unsigned int size);
  cRZMessage2Standard();
  virtual void vfn_0x00();
  virtual unsigned int AddRef();
  virtual unsigned int Release();
  virtual void vfn_0x0c(); virtual void vfn_0x10();
  virtual void SetType(unsigned int type);
  char pad_0x04[0x2c - 0x04];
};
struct cIGZMessageServer2 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual bool MessagePost(cRZMessage2Standard* msg, bool flag);
};
struct cISC4LotConfiguration;
struct cISC4Lot : cIGZUnknown {
  virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20();
  virtual cISC4LotConfiguration* GetLotConfiguration();
  virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
  virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
  virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
  virtual void GetLocation(int* x, int* z);
  virtual void GetSize(unsigned char* width, unsigned char* depth);
  virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
  virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
  virtual void vfn_0x7c(); virtual void vfn_0x80();
  virtual int GetState();
};
struct cISC4LotManager {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14();
  virtual cISC4Lot* GetLot(int x, int z, bool flag);
};
struct cISC424HourClock {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14();
  virtual int GetVisualTimeMode();
};
struct cISC4Simulator {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual int GetSimDateNumber();
};
struct cISC4Demand {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20();
  virtual float QueryDemandValue();
};
struct cISC4DemandSimulator {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14();
  virtual cISC4Demand* GetDemand(unsigned int type, unsigned int subtype);
};
extern cISC424HourClock* DAT_00b43dbc;
extern cISC4Simulator* DAT_00b43d5c;
extern cISC4DemandSimulator* DAT_00b43d74;
extern const float DAT_00a81054;
struct cISC4BuildingOccupant;
struct cCellRect {
  int left, top, right, bottom;
  cCellRect(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
};
struct cIGZMessageTarget2 : cIGZUnknown {
  virtual bool DoMessage(cIGZMessage2* msg);
};
struct cISC4LotDeveloper {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
  virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
  virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
  virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
  virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
  virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
  virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
  virtual cISC4Lot* SetNormalLotBaseTexture(cISC4Lot* lot, cISC4LotConfiguration* configuration, bool flag);
};
class cSC4LotDeveloper : public cISC4LotDeveloper, public cIGZMessageTarget2 {
public:
  bool DoMessage(cIGZMessage2* msg);
  void SwitchNightChangeBuildings(int mode);
  bool DoDailySimulation();
  void DoPowerChanged(cCellRect* cells);
  void DoOccupantInserted(void* occupant);
  void DoOccupantRemoved(void* occupant);
  void OnNewMonth() {}   // inferred: the compare tree has room for one more case, which leaves no code
  void DoAnimationTick(unsigned int seconds);
  void CreateLotProps(cISC4Lot* lot, cISC4LotConfiguration* configuration, bool flag);   // 0x006C7860
  void AddLotFlora(cISC4Lot* lot, cISC4LotConfiguration* configuration, bool flag);      // 0x006CD2B0
  void FUN_006c9c80(cISC4Lot* lot, cISC4LotConfiguration* configuration, bool flag);     // handles the configuration's objects of type 7

  char pad_0x08[0x14 - 0x08];
  cIGZMessageServer2* mMessageServer;
  char pad_0x18[0x24 - 0x18];
  cISC4LotManager* mLotManager;
  char pad_0x28[0x5d - 0x28];
  bool mFlag_0x5d;   // 0x5d and 0x5e are requests for the next pass of DoDailySimulation
  bool mFlag_0x5e;
  bool mHasDemand;
  int mField_0x60;   // a simulator date number, compared by DoDailySimulation
  std::deque<cISC4BuildingOccupant*> mOccupants;
  std::deque<cISC4BuildingOccupant*>::iterator mNext;
  int mNightMode;
};

#pragma code_seg(".text$006CD940")
bool cSC4LotDeveloper::DoMessage(cIGZMessage2* msg)
{
  switch (msg->GetType()) {
  case 0x8a07ae00: {
    cCellRect cells(msg->GetData1(), msg->GetData2(), msg->GetData3(), msg->GetData4());
    DoPowerChanged(&cells);
    return true;
  }
  // The developer is an agent of the simulator for three events: 0x66956810, new day
  // (0x66956814) and new month (0x66956816). Only the new day leaves code in the game; that
  // 0x66956816 has a case here is inferred from the compare tree.
  case 0x66956810:
    return true;
  case 0x66956816:
    OnNewMonth();
    break;
  case 0x44778234:
    switch (msg->GetData2()) {
    case 1:
      if (DAT_00b43dbc->GetVisualTimeMode() == 1) {
        SwitchNightChangeBuildings(1);
        cRZMessage2Standard* note = new cRZMessage2Standard();
        note->AddRef();
        note->SetType(0xa6b79621);
        mMessageServer->MessagePost(note, false);
        note->Release();
        return true;
      }
      mNightMode = 1;
      std::random_shuffle(mOccupants.begin(), mOccupants.end());
      mNext = mOccupants.begin();
      return true;
    case 0:
      if (DAT_00b43dbc->GetVisualTimeMode() == 2) {
        SwitchNightChangeBuildings(2);
        cRZMessage2Standard* note = new cRZMessage2Standard();
        note->AddRef();
        note->SetType(0xa6b79621);
        mMessageServer->MessagePost(note, false);
        note->Release();
        return true;
      }
      mNightMode = 2;
      std::random_shuffle(mOccupants.begin(), mOccupants.end());
      mNext = mOccupants.begin();
      return true;
    }
    break;
  case 0x278e6003:
    msg->GetData1();
    msg->GetData2();
    msg->GetData4();
    return true;
  case 0x26d31ec4:
    mField_0x60 = DAT_00b43d5c->GetSimDateNumber() + 0x1f;
    return true;
  case 0x66956814:
    return DoDailySimulation();
  case 0x69247dc7:
    mHasDemand = DAT_00b43d74->GetDemand(0x2000, 0x20000)->QueryDemandValue() > DAT_00a81054;
    return true;
  case 0x99ef1142: {
    unsigned int occupantType = msg->GetData3();
    if (occupantType == 0x278128a0) {
      DoOccupantInserted(msg->GetVoid1());
    } else if (occupantType == 0xc772bf98) {
      mFlag_0x5d = true;
      mFlag_0x5e = true;
    }
    break;
  }
  case 0x86ad10ee:
    if (mNightMode == 0) return false;
    DoAnimationTick(msg->GetData2() / 1000u);
    return true;
  case 0x99ef1143: {
    unsigned int occupantType = msg->GetData3();
    if (occupantType != 0x278128a0) {
      if (occupantType == 0xc772bf98) {
        mFlag_0x5d = true;
        mFlag_0x5e = true;
      }
      break;
    }
    DoOccupantRemoved(msg->GetVoid1());
    break;
  }
  case 0xe99b3d4d: {
    cISC4Lot* source;
    if (msg->GetIGZUnknown()->QueryInterface(0xe818fced, (void**)&source)) {
      int x, z;
      source->GetLocation(&x, &z);
      cISC4Lot* lot = mLotManager->GetLot(x, z, true);
      if (lot) {
        int state = lot->GetState();
        if (state == 3 || state == 4)
          SetNormalLotBaseTexture(lot, lot->GetLotConfiguration(), true);
      }
      source->Release();
    }
    return true;
  }
  case 0xe8bda2e7: {
    int what = msg->GetData1();
    int state = msg->GetData2();
    bool updateTexture = state == 3 || state == 4;
    bool addObjects = what == 2 && state == 3;
    if (!updateTexture && !addObjects) break;
    cISC4Lot* source = 0;
    if (msg->GetIGZUnknown()->QueryInterface(0xe818fced, (void**)&source)) {
      int x, z;
      unsigned char sourceWidth, sourceDepth, width, depth;
      source->GetLocation(&x, &z);
      source->GetSize(&sourceWidth, &sourceDepth);
      cISC4Lot* lot = mLotManager->GetLot(x, z, true);
      if (lot) {
        cISC4LotConfiguration* configuration = lot->GetLotConfiguration();
        if (configuration) {
          lot->GetSize(&width, &depth);
          if (sourceWidth == width && sourceDepth == depth) {
            if (updateTexture) SetNormalLotBaseTexture(lot, configuration, true);
            if (addObjects) {
              CreateLotProps(lot, configuration, true);
              AddLotFlora(lot, configuration, true);
              FUN_006c9c80(lot, configuration, true);
            }
          }
        }
      }
      source->Release();
    }
    break;
  }
  }
  return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 006CD940
// cleaner: The self-assignment mDay = mDay under the invented case 0x66956815 is replaced by an empty handler for the new month message 0x66956816 (inferred: Init subscribes to it), and classes and methods have their real names (cISC4Lot, cISC424HourClock, cISC4DemandSimulator, CreateLotProps), while members whose guessed names did not fit are named after their offsets (mFlag_0x5d, mField_0x60); the behaviour is the same.
