// Sarillo Creative Co.

#include "UI/PlayerMenu/ProtoStatHeader.h"

#include "Components/TextBlock.h"

void UProtoStatHeader::SetBackpackStats(float Backpack, float BackpackMax)
{
	if (!IsValid(BackpackText))
	{
		return;
	}

	BackpackText->SetText(FText::Format(
		NSLOCTEXT("ProtoStatHeader", "BackpackFormat", "Backpack {0} / {1}"),
		FText::AsNumber(Backpack),
		FText::AsNumber(BackpackMax)));
}
