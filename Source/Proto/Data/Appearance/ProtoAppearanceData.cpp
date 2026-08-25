// Sarillo Creative Co.

#include "Data/Appearance/ProtoAppearanceData.h"

TArray<FText> UProtoAppearanceData::ValidateData() const
{
	TArray<FText> Warnings;

	if (AppearanceId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoAppearanceValidation", "MissingAppearanceId", "AppearanceId is None."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoAppearanceValidation", "MissingDisplayName", "DisplayName is empty."));
	}

	if (Sex == EProtoCharacterSex::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoAppearanceValidation", "MissingSex", "Sex is None."));
	}

	if (Race == EProtoCharacterRace::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoAppearanceValidation", "MissingRace", "Race is None."));
	}

	if (!IsValid(CharacterMesh))
	{
		Warnings.Add(NSLOCTEXT("ProtoAppearanceValidation", "MissingCharacterMesh", "CharacterMesh is missing."));
	}

	if (!IsValid(SkinMaterial) && SkinColorParameterName.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoAppearanceValidation", "MissingSkinSetup", "SkinMaterial is missing and SkinColorParameterName is None."));
	}

	for (const int32 MaterialSlot : SkinMaterialSlots)
	{
		if (MaterialSlot < 0)
		{
			Warnings.Add(NSLOCTEXT("ProtoAppearanceValidation", "InvalidSkinMaterialSlot", "SkinMaterialSlots contains a negative slot index."));
			break;
		}
	}

	return Warnings;
}
