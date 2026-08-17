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
		NSLOCTEXT("ProtoStatHeader", "BackpackFormat", "BP: {0} / {1}"),
		FText::AsNumber(Backpack),
		FText::AsNumber(BackpackMax)));
}

void UProtoStatHeader::SetCurrency(int32 Currency)
{
	if (!IsValid(CurrencyText))
	{
		return;
	}

	CurrencyText->SetText(FText::Format(
		NSLOCTEXT("ProtoStatHeader", "CurrencyFormat", "Currency | {0}"),
		FText::AsNumber(Currency)));
}
