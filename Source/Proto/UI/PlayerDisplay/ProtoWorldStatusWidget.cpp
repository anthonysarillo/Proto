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
	CaptureDefaultStatusTextStyle();
	ClearWorldStatus();
}

void UProtoWorldStatusWidget::CaptureDefaultStatusTextStyle()
{
	if (bDefaultStatusTextStyleCaptured || !IsValid(StatusTextBlock))
	{
		return;
	}

	DefaultStatusTextFont = StatusTextBlock->GetFont();
	DefaultStatusTextColor = StatusTextBlock->GetColorAndOpacity();
	DefaultStatusTextShadowOffset = StatusTextBlock->GetShadowOffset();
	DefaultStatusTextShadowColor = StatusTextBlock->GetShadowColorAndOpacity();
	bDefaultStatusTextStyleCaptured = true;
}

void UProtoWorldStatusWidget::RestoreDefaultStatusTextStyle()
{
	if (!bDefaultStatusTextStyleCaptured || !IsValid(StatusTextBlock))
	{
		return;
	}

	StatusTextBlock->SetFont(DefaultStatusTextFont);
	StatusTextBlock->SetColorAndOpacity(DefaultStatusTextColor);
	StatusTextBlock->SetShadowOffset(DefaultStatusTextShadowOffset);
	StatusTextBlock->SetShadowColorAndOpacity(DefaultStatusTextShadowColor);
}

void UProtoWorldStatusWidget::ApplyStatusTextStyle(const FProtoWorldStatusTextStyle& TextStyle)
{
	if (!TextStyle.bOverrideTextStyle)
	{
		return;
	}

	if (!IsValid(StatusTextBlock))
	{
		return;
	}

	FSlateFontInfo StatusFont = StatusTextBlock->GetFont();
	StatusFont.OutlineSettings.OutlineSize = FMath::Max(0, TextStyle.OutlineSize);
	StatusFont.OutlineSettings.OutlineColor = TextStyle.OutlineColor;
	StatusTextBlock->SetFont(StatusFont);
	StatusTextBlock->SetShadowOffset(TextStyle.ShadowOffset);
	StatusTextBlock->SetShadowColorAndOpacity(TextStyle.ShadowColor);
}

void UProtoWorldStatusWidget::SetWorldStatus(const FText& StatusText, EProtoWorldStatusType StatusType, FLinearColor StatusColor)
{
	SetWorldStatusWithStyle(StatusText, StatusType, StatusColor, FProtoWorldStatusTextStyle());
}

void UProtoWorldStatusWidget::SetWorldStatusWithStyle(
	const FText& StatusText,
	EProtoWorldStatusType StatusType,
	FLinearColor StatusColor,
	const FProtoWorldStatusTextStyle& TextStyle)
{
	if (StatusText.IsEmpty() || StatusType == EProtoWorldStatusType::None)
	{
		ClearWorldStatus();
		return;
	}

	if (IsValid(StatusTextBlock))
	{
		RestoreDefaultStatusTextStyle();
		ApplyStatusTextStyle(TextStyle);
		StatusTextBlock->SetText(FormatWorldStatusText(StatusText));
		if (TextStyle.bOverrideTextColor)
		{
			StatusTextBlock->SetColorAndOpacity(FSlateColor(StatusColor));
		}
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
