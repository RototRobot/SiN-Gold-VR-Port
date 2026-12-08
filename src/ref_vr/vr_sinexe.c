#include <windows.h>

#include "ref_vr.h"
#include "vr_sinexe.h"
#include "vrlog.h"

static const sin_build_t builds[] = {
	/* Steam, sin.exe of 1,445,888 bytes */
	{ "Steam", 0x5E3B9EE5,
		0xF11B, 0xEC50, 0x15F2D, 0x84EE0,
		0x9B8C8, 0x9B8D0,
		0x747F, 0x25520, 0x1A707, 0x208F0,
		0x718C, 0x726E, 0x7572, 0x194DD,
		0x7580, 0x191E0 },
	/* GOG, sin.exe of 1,436,160 bytes */
	{ "GOG", 0x5E701CF0,
		0xF10B, 0xEC30, 0x15EDD, 0x84EE0,
		0x9A178, 0x9A180,
		0x744F, 0x25500, 0x1A6B7, 0x208B0,
		0x715C, 0x723E, 0x7542, 0x1948D,
		0x7550, 0x19190 },
};

const sin_build_t *vr_sin_build(void)
{
	static const sin_build_t *build;
	const BYTE *base;
	const IMAGE_NT_HEADERS *nt;
	int i;

	if (build)
	{
		return build;
	}

	build = &builds[0];
	base = (const BYTE *)GetModuleHandleA(NULL);
	if (!base)
	{
		return build;
	}
	nt = (const IMAGE_NT_HEADERS *)(base + ((const IMAGE_DOS_HEADER *)base)->e_lfanew);
	if (nt->Signature != IMAGE_NT_SIGNATURE)
	{
		return build;
	}

	for (i = 0; i < (int)(sizeof(builds) / sizeof(builds[0])); ++i)
	{
		if (nt->FileHeader.TimeDateStamp == builds[i].timestamp)
		{
			build = &builds[i];
			vrlog("VR: sin.exe is the %s build", build->name);
			return build;
		}
	}

	vrlog("VR: sin.exe is a build this does not know (timestamp 0x%08X) - trying Steam's places, "
		"which are checked before they are used", (unsigned)nt->FileHeader.TimeDateStamp);
	return build;
}
