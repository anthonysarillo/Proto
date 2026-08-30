// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoActiveEffectEntry.h"

#include "Components/TextBlock.h"

void UProtoActiveEffectEntry::SetActiveEffectText(const FText& EffectName, const FText& DurationText)
{
	if (IsValid(EffectNameText))
	{
		EffectNameText->SetText(EffectName);
	}

	if (IsValid(EffectDurationText))
	{
		EffectDurationText->SetText(DurationText);
	}
}
