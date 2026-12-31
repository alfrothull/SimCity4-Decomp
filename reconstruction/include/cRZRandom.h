#ifndef SC4_CRZRANDOM_H
#define SC4_CRZRANDOM_H
// cRZRandom and cRZRandomSuper: the framework's random number generators (0x18 and 0x9C8 bytes).
// The names of the classes and of the functions with an address are the original ones (names/mac64_pairs.tsv, GZFrame/Rizzo/source/RZRandom.cpp).
typedef unsigned int uint32_t;   // as in gzcom.h, which some sources with declarations of their own cannot include
typedef int int32_t;

// A linear congruential generator.
class cRZRandom
{
public:
	cRZRandom(uint32_t seed = 0xFFFFFFFF);                                   // 0x00913A5C

	void Seed(uint32_t seed);                                                // 0x00913667
	uint32_t RandomUint32Uniform();                                          // 0x00913696
	uint32_t RandomUint32Uniform(uint32_t upper);                            // 0x009136B1
	int32_t RandomSint32RangeUniform(int32_t lower, int32_t upper);          // 0x009136CA
	int32_t RandomSint32RangeGaussianFast(int32_t lower, int32_t upper);     // 0x009136DF
	double RandomDoubleUniform();                                            // 0x0091372E
	double RandomDoubleRangeUniform(double lower, double upper);             // 0x00913761
	double RandomDoubleGaussian();                                           // 0x00913777
	double RandomDoubleRangeGaussian(double lower, double upper);            // 0x0091381F
	double RandomDoubleRangeGaussianFast(double lower, double upper);        // 0x0091386B

protected:
	uint32_t integerSeed;          // +0x00
	uint32_t doubleSeed;           // +0x04
	int hasSavedGaussianNoise;     // +0x08
	double savedGaussianNoise;     // +0x10
};

// A Mersenne Twister with 624 words of state.
class cRZRandomSuper
{
public:
	cRZRandomSuper(uint32_t seed);                                           // 0x00913B74

	void Seed(uint32_t seed);                                                // 0x00913A72
	uint32_t RandomUint32Uniform();                                          // 0x009139B9
	uint32_t RandomUint32Uniform(uint32_t upper);                            // 0x00913A06
	int32_t RandomSint32RangeUniform(int32_t lower, int32_t upper);          // 0x00913A14
	double RandomDoubleUniform();                                            // 0x00913A29
	double RandomDoubleRangeUniform(double lower, double upper);             // 0x00913A46
	uint32_t RandWeighted(uint32_t count, const double *weights);            // 0x00913AD3, our name

protected:
	void Reload();                                                           // 0x009138A9

	uint32_t state[624];   // +0x000
	uint32_t *pNext;       // +0x9C0
	int left;              // +0x9C4
};

#endif
