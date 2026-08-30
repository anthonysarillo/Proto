// Sarillo Creative Co.

#include "UI/PlayerDisplay/ProtoWorldStatusWidget.h"

#include "Components/Border.h"
#include "Components/TextBlock.h"

namespace
{
	FText FormatWorldStatusText(const FText& StatusText)
	{
		const FString StatusString = StatusText.ToString().TrimStartAndEnd();
		if (StatusString.IsEmpty())
		{
			return FText::GetEmpty();
		}

		if (StatusString.StartsWith(TEXT("(")) && StatusString.EndsWith(TEXT(")")))
		{
			return FText::FromString(StatusString);
		}

		return FText::FromString(FString::Printf(TEXT("(%s)"), *StatusString));
	}
}

void UProtoWorldStatusWidget::NativeConstruct()
{
	Super::NativeConstruct();
	ClearWorldStatus();
}

void UProtoWorldStatusWidget::SetWorldStatus(const FText& StatusText, EProtoWorldStatusType StatusType, FLinearColor StatusColor)
{
	if (StatusText.IsEmpty() || StatusType == EProtoWorldStatusType::None)
	{
		ClearWorldStatus();
		return;
	}

	if (IsValid(StatusTextBlock))
	{
		StatusTextBlock->SetText(FormatWorldStatusText(StatusText));
		StatusTextBlock->SetColorAndOpacity(FSlateColor(StatusColor));
		StatusTextBlock->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	if (IsValid(StatusBorder))
	{
		StatusBorder->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	SetVisibility(ESlateVisibility::HitTestInvisible);
	K2_OnWorldStatusShown(StatusText, StatusType, StatusColor);
}

void UProtoWorldStatusWidget::ClearWorldStatus()
{
	if (IsValid(StatusTextBlock))
	{
		StatusTextBlock->SetText(FText::GetEmpty());
		StatusTextBlock->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (IsValid(StatusBorder))
	{
		StatusBorder->SetVisibility(ESlateVisibility::Collapsed);
	}

	SetVisibility(ESlateVisibility::Collapsed);
	K2_OnWorldStatusHidden();
}
