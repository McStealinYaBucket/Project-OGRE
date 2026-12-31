/* GfxBase/FrameRateManager.cpp -- October 2013. Only what the view calls so far. */

namespace RBX
{
	// The 2013 FrameRateManager as RbxOgre reads it.
	struct FrameRateManager2013
	{
		float getDetailDistance_unk0x006c3b20();

		struct Level						// 0x48 bytes
		{
			char m_unk0x00[0x18];
			float detailDistance;			// 0x18
			char m_unk0x1c[0x48 - 0x1c];
		};

		char m_unk0x00[0x34];
		int level;							// 0x34
		char m_unk0x38[0x108 - 0x38];
		const Level* levels;				// 0x108
	};

	// FUNCTION: STUDIO 0x006c3b20
	float FrameRateManager2013::getDetailDistance_unk0x006c3b20()
	{
		const float distance = levels[level].detailDistance;
		return distance * distance;
	}
}
