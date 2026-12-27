#include <algorithm>
#include <vector>
#include "gzcom.h"

struct cS3DVector3_00593120
{
	float x, y, z;
	cS3DVector3_00593120() {}
	cS3DVector3_00593120(const cS3DVector3_00593120 &v) : x(v.x), y(v.y), z(v.z) {}
	float operator[](int i) const { return (&x)[i]; }
};
struct cS3DBox_00593120 { cS3DVector3_00593120 min, max; };
struct cS3DColor_00593120
{
	float r, g, b, a;
	cS3DColor_00593120(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
};

class cViewVolume_00593120 { public: bool Intersects(const cS3DVector3_00593120 &min, const cS3DVector3_00593120 &max) const; };   // 0x007F6770
class cISC4Camera_00593120
{
public:
	virtual void vfn_0x00_00593120(); virtual void vfn_0x04_00593120(); virtual void vfn_0x08_00593120(); virtual void vfn_0x0C_00593120();
	virtual void vfn_0x10_00593120(); virtual void vfn_0x14_00593120(); virtual void vfn_0x18_00593120(); virtual void vfn_0x1C_00593120();
	virtual cViewVolume_00593120 *GetViewVolume();   // +0x20
};

struct tDrawOptions_00593120
{
	char pad_0x000[0x1BC];
	bool drawParticles;       // +0x1BC
	char pad_0x1BD[0x35C - 0x1BD];
	bool drawBoundingBoxes;   // +0x35C
	char pad_0x35D[0x39C - 0x35D];
	bool effectsDisabled;     // +0x39C
	char pad_0x39D[0x3FC - 0x39D];
	bool drawDebugInfo;       // +0x3FC
};
struct tDrawBudget_00593120 { char pad_0x00[0xE4]; int particleLimit; };                          // +0xE4
class SC4Percentage_00593120
{
public:
	SC4Percentage_00593120() : value(0.0f) {}
	SC4Percentage_00593120(float v) : value(v) {}
	operator float() const { return value; }
private:
	float value;
};

struct tDrawDetail_00593120 { char pad_0x00[0x94]; SC4Percentage_00593120 maxScale; char pad_0x98[0x24]; float damping; };   // +0x94, +0xBC
struct tDrawSettings_00593120
{
	char pad_0x00[0xC];
	tDrawOptions_00593120 *options;   // +0x0C
	char pad_0x10[8];
	tDrawBudget_00593120 *budget;     // +0x18
	char pad_0x1C[8];
	tDrawDetail_00593120 *detail;     // +0x24
};
struct SC4DrawContext_00593120
{
	void DrawBox(const cS3DBox_00593120 &box, const cS3DColor_00593120 &color);   // 0x007D5030
	char pad_0x00[0x18];
	uint32_t rotation;        // +0x18
	char pad_0x1C[0x1C];
	tDrawSettings_00593120 *settings;  // +0x38
};

struct tEffectDescription_00593120
{
	uint32_t pad_flags : 4;
	uint32_t alwaysVisible : 1;
	bool IsAlwaysVisible() const { return alwaysVisible; }
	char pad_0x04[0xD4];
	float depthOffset;   // +0xD8
};
class cEffectBase_00593120
{
public:
	virtual void vfn_0x00_00593120(); virtual void vfn_0x04_00593120();
	virtual bool IsActive();   // +0x08
	virtual void vfn_0x0C_00593120(); virtual void vfn_0x10_00593120(); virtual void vfn_0x14_00593120(); virtual void vfn_0x18_00593120();
	virtual void vfn_0x1C_00593120(); virtual void vfn_0x20_00593120();
};
class cSoundEffect_00593120 : public cEffectBase_00593120
{
public:
	virtual void Update(float elapsed);   // +0x24
};
class cParticleEffect_00593120 : public cEffectBase_00593120
{
public:
	virtual void Draw(float elapsed, SC4DrawContext_00593120 *context);   // +0x24
	cS3DBox_00593120 GetBoundingBox() const;                              // 0x005B26F0

	char pad_0x04[0x14];
	uint32_t mParticleCount;            // +0x18
	char pad_0x1C[8];
	tEffectDescription_00593120 *mDescription;   // +0x24
	char pad_0x28[0x194 - 0x28];
	cS3DVector3_00593120 mPosition;              // +0x194
	cS3DBox_00593120 mBounds;                    // +0x1A0
};
class cEffectA_00593120 : public cParticleEffect_00593120 {};
class cEffectB_00593120 : public cParticleEffect_00593120 {};
class cEffectC_00593120 : public cParticleEffect_00593120 {};

template <class T> struct cEffectPool_00593120
{
	std::vector<T *> mItems;
	std::vector<unsigned int> mActive;   // indices into mItems
	std::vector<unsigned int> mFree;
};

// an effect with its distance along the view axis
struct tDepthEntry_00593120
{
	float depth;
	cParticleEffect_00593120 *effect;
	tDepthEntry_00593120() {}
	tDepthEntry_00593120(float d, cParticleEffect_00593120 *e) : depth(d), effect(e) {}
	tDepthEntry_00593120(const tDepthEntry_00593120 &src) : depth(src.depth), effect(src.effect) {}
};
struct tDepthLess_00593120 { bool operator()(const tDepthEntry_00593120 &a, const tDepthEntry_00593120 &b) const { return a.depth < b.depth; } };

class cSC4EffectMaps_00593120 { public: void Draw(SC4DrawContext_00593120 *context); };   // 0x00586720

class cIGZSystemService { public: virtual void vfn_0x00_00593120(); };
class cISC4EffectDrawer_00593120 { public: virtual bool Draw(SC4DrawContext_00593120 *context); };

class cSC4EffectsManager_00593120 : public cIGZSystemService, public cISC4EffectDrawer_00593120
{
public:
	virtual bool Draw(SC4DrawContext_00593120 *context);
	void Update();                                                // 0x005922A0

private:
	void DrawDebugInfo_00593120(SC4DrawContext_00593120 *context, float elapsed);   // 0x0058E870
	void UpdateShake_00593120(float elapsed);                              // 0x0058EC40

	char pad_0x008[0x1B8 - 8];
	float mPendingTime;                              // +0x1B8
	float mElapsedTime;                              // +0x1BC
	char pad_0x1C0[0xBC4 - 0x1C0];
	cEffectPool_00593120<cSoundEffect_00593120> mPool0xBC4;
	cEffectPool_00593120<cEffectA_00593120> mPool0xBE8;
	char pad_0xC0C[0xC30 - 0xC0C];
	cEffectPool_00593120<cEffectB_00593120> mPool0xC30;
	cEffectPool_00593120<cEffectC_00593120> mPool0xC54;
	char pad_0xC78[0xC90 - 0xC78];
	uint32_t mParticleCount;                         // +0xC90
	int mPlayingCount;                               // +0xC94
	int mVisibleCount;                               // +0xC98
	int mSoundCount;                                 // +0xC9C
	float mParticleScale;                            // +0xCA0
	char pad_0xCA4[0xD48 - 0xCA4];
	float mDebugTime;                                // +0xD48
	char pad_0xD4C[0xD8C - 0xD4C];
	float mShakeTime;                                // +0xD8C
	char pad_0xD90[8];
	cSC4EffectMaps_00593120 *mEffectMaps;                     // +0xD98
	bool mDrawEffectMaps;                            // +0xD9C
	int pad_0xDA0;
	std::vector<tDepthEntry_00593120> mVisible;               // +0xDA4
	std::vector<cParticleEffect_00593120 *> mHidden;          // +0xDB0
	char pad_0xDBC[0xDE0 - 0xDBC];
	cISC4Camera_00593120 *mCamera;                            // +0xDE0
};

#pragma code_seg(".text$00593120")
bool cSC4EffectsManager_00593120::Draw(SC4DrawContext_00593120 *context)
{
	typedef std::vector<unsigned int>::iterator tIndexIterator_00593120;

	if (context->settings->options->effectsDisabled)
		return true;
	if (mDrawEffectMaps)
		mEffectMaps->Draw(context);
	mVisible.clear();
	mHidden.clear();

	int axis;
	float direction;
	switch (context->rotation)
	{
	case 0:
		direction = 1.0f;
		axis = 2;
		break;
	case 1:
		direction = -1.0f;
		axis = 0;
		break;
	case 2:
		direction = -1.0f;
		axis = 2;
		break;
	case 3:
		direction = 1.0f;
		axis = 0;
		break;
	}

	{
		for (tIndexIterator_00593120 it = mPool0xBE8.mActive.begin(); it != mPool0xBE8.mActive.end(); ++it)
		{
			if (mPool0xBE8.mItems[*it]->IsActive())
			{
				cEffectA_00593120 *&effect = mPool0xBE8.mItems[*it];
				cS3DBox_00593120 box = effect->GetBoundingBox();
				if (!effect->mDescription->IsAlwaysVisible() && !mCamera->GetViewVolume()->Intersects(box.min, box.max))
					mHidden.push_back(effect);
				else
				{
					cS3DVector3_00593120 position = effect->mPosition;
					mVisible.push_back(tDepthEntry_00593120(direction * position[axis] + effect->mDescription->depthOffset, effect));
				}
			}
		}
	}
	{
		for (tIndexIterator_00593120 it = mPool0xC30.mActive.begin(); it != mPool0xC30.mActive.end(); ++it)
		{
			if (mPool0xC30.mItems[*it]->IsActive())
			{
				cEffectB_00593120 *&effect = mPool0xC30.mItems[*it];
				cS3DBox_00593120 box = effect->GetBoundingBox();
				if (!effect->mDescription->IsAlwaysVisible() && !mCamera->GetViewVolume()->Intersects(box.min, box.max))
					mHidden.push_back(effect);
				else
				{
					cS3DVector3_00593120 position = effect->mPosition;
					mVisible.push_back(tDepthEntry_00593120(direction * position[axis] + effect->mDescription->depthOffset, effect));
				}
			}
		}
	}
	{
		for (tIndexIterator_00593120 it = mPool0xC54.mActive.begin(); it != mPool0xC54.mActive.end(); ++it)
		{
			if (mPool0xC54.mItems[*it]->IsActive())
			{
				cEffectC_00593120 *&effect = mPool0xC54.mItems[*it];
				cS3DBox_00593120 box = effect->GetBoundingBox();
				if (!effect->mDescription->IsAlwaysVisible() && !mCamera->GetViewVolume()->Intersects(box.min, box.max))
					mHidden.push_back(effect);
				else
				{
					cS3DVector3_00593120 position = effect->mPosition;
					mVisible.push_back(tDepthEntry_00593120(direction * position[axis] + effect->mDescription->depthOffset, effect));
				}
			}
		}
	}

	{
		float limit = (float)context->settings->budget->particleLimit;
		float maxScale = context->settings->detail->maxScale;
		float damping = context->settings->detail->damping;
		float count = (float)mParticleCount;
		if (count > limit)
			mParticleScale *= (limit * (1.0f - damping)) / count + damping;
		else if (mParticleScale < maxScale)
		{
			mParticleScale *= limit * (1.0f - damping) + count * damping;
			if (mParticleScale < count * maxScale)
				mParticleScale /= count;
			else
				mParticleScale = maxScale;
		}
	}
	mParticleCount = 0;
	std::sort(mVisible.begin(), mVisible.end(), tDepthLess_00593120());

	if (context->settings->options->drawParticles)
	{
		for (std::vector<tDepthEntry_00593120>::iterator it = mVisible.begin(); it != mVisible.end(); ++it)
		{
			it->effect->Draw(mElapsedTime, context);
			mParticleCount += it->effect->mParticleCount;
		}
		for (std::vector<cParticleEffect_00593120 *>::reverse_iterator hidden = mHidden.rbegin(); hidden != mHidden.rend(); ++hidden)
			(*hidden)->Draw(mElapsedTime, 0);
	}
	if (context->settings->options->drawBoundingBoxes)
	{
		for (std::vector<tDepthEntry_00593120>::iterator it = mVisible.begin(); it != mVisible.end(); ++it)
			context->DrawBox(it->effect->GetBoundingBox(), cS3DColor_00593120(0.0f, 1.0f, 0.0f, 0.3f));
	}

	mSoundCount = 0;
	{
		for (tIndexIterator_00593120 it = mPool0xBC4.mActive.begin(); it != mPool0xBC4.mActive.end(); ++it)
		{
			if (mPool0xBC4.mItems[*it]->IsActive())
			{
				mPool0xBC4.mItems[*it]->Update(mElapsedTime);
				++mSoundCount;
			}
		}
	}
	mVisibleCount = mVisible.size();
	if (mDebugTime > 0.0f && context->settings->options->drawDebugInfo)
		DrawDebugInfo_00593120(context, mElapsedTime);
	if (mShakeTime > 0.0f)
		UpdateShake_00593120(mElapsedTime);
	Update();
	mElapsedTime = 0.0f;
	mPendingTime = 0.0f;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
