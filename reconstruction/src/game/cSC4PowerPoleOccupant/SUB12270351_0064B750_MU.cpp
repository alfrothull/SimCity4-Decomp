// cSC4PowerPoleOccupant_0064B750::DrawPowerlines (names inferred): the wires between two poles as flat strips, then the water wires as squares.
#include <hash_map>
#include <vector>
#include <list>
#include <math.h>
#pragma intrinsic(sqrt)
typedef unsigned int uint32_t;

extern const float DAT_00b0c0ac_0064B750;       // 1.0f, numerator of the normalisation
struct cS3DVector2_0064B750
{
	float x, y;
	cS3DVector2_0064B750() : x(0.0f), y(0.0f) {}
	cS3DVector2_0064B750(float ax, float ay) : x(ax), y(ay) {}
	float Length() const { return sqrtf(x * x + y * y); }
	cS3DVector2_0064B750 operator*(float scale) const { return cS3DVector2_0064B750(x * scale, y * scale); }
	void Normalize_0064B750()
	{
		float scale = DAT_00b0c0ac_0064B750 / Length();
		x *= scale;
		y *= scale;
	}
};
struct cS3DVector3_0064B750
{
	float x, y, z;
	cS3DVector3_0064B750(const cS3DVector3_0064B750 &other) : x(other.x), y(other.y), z(other.z) {}
	cS3DVector3_0064B750 &operator=(const cS3DVector3_0064B750 &other) { x = other.x; y = other.y; z = other.z; return *this; }
};
struct sTexturedVertex_0064B750 { float x, y, z, u, v; };
typedef std::vector<cS3DVector3_0064B750> tWirePoints_0064B750;
class cSC4PowerPoleOccupant_0064B750;
class cISC4WireModel_0064B750;
struct tPoleConnection_0064B750                                          // 0x2c bytes
{
	cSC4PowerPoleOccupant_0064B750 *pole;                                // +0x00
	std::list<cISC4WireModel_0064B750 *> models;                         // +0x04
	bool field_0x08;
	bool ownsWires;                                             // +0x09
	uint32_t cellX, cellZ;                                      // +0x0c
	std::vector<tWirePoints_0064B750> wires;                             // +0x14
	std::vector<tWirePoints_0064B750> waterWires;                        // +0x20
};
struct sTextureBinding_0064B750 { uint32_t *texture; };
typedef std::hash_map<unsigned long, sTextureBinding_0064B750 *> tTextureMap_0064B750;
extern tTextureMap_0064B750 DAT_00b46784_0064B750;                                // textures by instance
extern std::vector<float> DAT_00b46798_0064B750;                         // line width per zoom level
class SC4DrawContext_0064B750
{
public:
	void SetTexture(uint32_t texture, int stage);                                           // 0x7D4070
	void DrawPrims(int primitive, int format, int count, const sTexturedVertex_0064B750 *vertices);  // 0x7D2990
};
class cSC4PowerPoleOccupant_0064B750
{
public:
	virtual void QueryInterface();
	void DrawPowerlines(SC4DrawContext_0064B750 *context);
private:
	char pad_0x04[0xac - 0x04];
	std::vector<tPoleConnection_0064B750> mConnections;                  // +0xac
	char pad_0xb8[0xc4 - 0xb8];
	uint32_t mZoom;                                             // +0xc4
};
#pragma code_seg(".text$0064B750")
void cSC4PowerPoleOccupant_0064B750::DrawPowerlines(SC4DrawContext_0064B750 *context)
{
	if (DAT_00b46798_0064B750[mZoom] <= 0.0f)
		return;
	sTexturedVertex_0064B750 vertices[4];
	for (std::vector<tPoleConnection_0064B750>::iterator connection = mConnections.begin(), lastConnection = mConnections.end();
		connection != lastConnection; ++connection)
	{
		if (!connection->ownsWires)
			continue;
		tTextureMap_0064B750::iterator texture = DAT_00b46784_0064B750.find(0xaa9da78e);
		context->SetTexture(*texture->second->texture, 0);
		for (std::vector<tWirePoints_0064B750>::iterator wire = connection->wires.begin(), lastWire = connection->wires.end(); wire != lastWire; ++wire)
		{
			int count = wire->size();
			for (int i = 0; i < count - 1; ++i)
			{
				cS3DVector3_0064B750 start = (*wire)[i];
				cS3DVector3_0064B750 end = (*wire)[i + 1];
				const float &width = DAT_00b46798_0064B750[mZoom];
				cS3DVector2_0064B750 delta(end.x - start.x, end.z - start.z);
				cS3DVector2_0064B750 direction = delta * (DAT_00b0c0ac_0064B750 / delta.Length());
				cS3DVector2_0064B750 normal(direction.y, -direction.x);
				vertices[0].x = start.x - normal.x * width;
				vertices[0].z = start.z - normal.y * width;
				vertices[0].y = start.y;
				vertices[1].x = normal.x * width + start.x;
				vertices[1].z = normal.y * width + start.z;
				vertices[1].y = start.y;
				vertices[2].x = normal.x * width + end.x;
				vertices[2].z = normal.y * width + end.z;
				vertices[2].y = end.y;
				vertices[3].x = end.x - normal.x * width;
				vertices[3].z = end.z - normal.y * width;
				vertices[3].y = end.y;
				vertices[0].v = 0.0f;
				vertices[1].v = 1.0f;
				vertices[2].v = 1.0f;
				vertices[3].v = 0.0f;
				vertices[0].u = 0.0f;
				vertices[1].u = 0.0f;
				vertices[3].u = vertices[2].u = cS3DVector2_0064B750(end.x - start.x, end.z - start.z).Length() * 0.125f;
				context->DrawPrims(6, 2, 4, vertices);
			}
		}
		if (!connection->waterWires.empty())
		{
			texture = DAT_00b46784_0064B750.find(0xc9af0fcd);
			context->SetTexture(*texture->second->texture, 0);
			for (std::vector<tWirePoints_0064B750>::iterator wire = connection->waterWires.begin(), lastWire = connection->waterWires.end(); wire != lastWire; ++wire)
			{
				int count = wire->size() - 1;
				for (int i = 0; i < count; ++i)
				{
					cS3DVector3_0064B750 center = (*wire)[i];
					const float &width = DAT_00b46798_0064B750[mZoom];
					vertices[0].x = center.x - width * 4.0f;
					vertices[0].z = center.z - width * 4.0f;
					vertices[0].y = center.y;
					vertices[1].x = center.x - width * 4.0f;
					vertices[1].z = center.z + width * 4.0f;
					vertices[1].y = center.y;
					vertices[2].x = center.x + width * 4.0f;
					vertices[2].z = center.z + width * 4.0f;
					vertices[2].y = center.y;
					vertices[3].x = center.x + width * 4.0f;
					vertices[3].z = center.z - width * 4.0f;
					vertices[3].y = center.y;
					vertices[0].v = 0.0f;
					vertices[1].v = 1.0f;
					vertices[2].v = 1.0f;
					vertices[3].v = 0.0f;
					vertices[0].u = 0.0f;
					vertices[1].u = 0.0f;
					vertices[2].u = 1.0f;
					vertices[3].u = 1.0f;
					context->DrawPrims(6, 2, 4, vertices);
				}
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
