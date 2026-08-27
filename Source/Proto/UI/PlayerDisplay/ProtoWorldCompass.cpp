// Sarillo Creative Co.


#include "ProtoWorldCompass.h"

#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UProtoWorldCompassMarker::SetMarkerViewData(const FProtoCompassMarkerViewData& NewMarkerViewData, bool bBlinkVisible)
{
	if (!IsValid(MarkerImage))
	{
		return;
	}

	FLinearColor MarkerColor = NewMarkerViewData.MarkerColor;
	if (NewMarkerViewData.bBlink && !bBlinkVisible)
	{
		MarkerColor.A *= 0.2f;
	}

	MarkerImage->SetColorAndOpacity(MarkerColor);
	SetVisibility(ESlateVisibility::HitTestInvisible);
}

void UProtoWorldCompass::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	RunningTime += InDeltaTime;
}

void UProtoWorldCompass::RefreshCompass(UProtoCompassComponent* CompassComponent)
{
	if (!IsValid(CompassComponent))
	{
		ClearCompass();
		return;
	}

	RefreshDirectionTexts(CompassComponent);

	if (!IsValid(MarkerCanvas) || !IsValid(CompassMarkerClass))
	{
		ClearMarkerWidgets();
		return;
	}

	const TArray<FProtoCompassMarkerViewData> MarkerData = CompassComponent->BuildCompassMarkerViewData();
	EnsureMarkerWidgetCount(MarkerData.Num());

	const bool bBlinkVisible = IsBlinkVisible();
	for (int32 MarkerIndex = 0; MarkerIndex < MarkerWidgets.Num(); ++MarkerIndex)
	{
		UProtoWorldCompassMarker* MarkerWidget = MarkerWidgets[MarkerIndex];
		if (!IsValid(MarkerWidget))
		{
			continue;
		}

		if (!MarkerData.IsValidIndex(MarkerIndex))
		{
			MarkerWidget->SetVisibility(ESlateVisibility::Collapsed);
			continue;
		}

		const FProtoCompassMarkerViewData& ViewData = MarkerData[MarkerIndex];
		MarkerWidget->SetMarkerViewData(ViewData, bBlinkVisible);

		if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(MarkerWidget->Slot))
		{
			const float MarkerX = (CompassWidth * 0.5f) + (ViewData.NormalizedOffset * CompassWidth * 0.5f) - (MarkerSize.X * 0.5f);
			CanvasSlot->SetPosition(FVector2D(MarkerX, 0.f));
			CanvasSlot->SetSize(MarkerSize);
			CanvasSlot->SetAutoSize(false);
		}
	}
}

void UProtoWorldCompass::ClearCompass()
{
	ClearMarkerWidgets();
	HideDirectionTexts();
}

bool UProtoWorldCompass::IsBlinkVisible() const
{
	if (BlinkPeriod <= 0.f)
	{
		return true;
	}

	const int32 BlinkStep = FMath::FloorToInt(RunningTime / BlinkPeriod);
	return BlinkStep % 2 == 0;
}

void UProtoWorldCompass::EnsureMarkerWidgetCount(int32 DesiredCount)
{
	if (!IsValid(MarkerCanvas) || !IsValid(CompassMarkerClass))
	{
		return;
	}

	while (MarkerWidgets.Num() < DesiredCount)
	{
		UProtoWorldCompassMarker* NewMarkerWidget = CreateWidget<UProtoWorldCompassMarker>(GetOwningPlayer(), CompassMarkerClass);
		if (!IsValid(NewMarkerWidget))
		{
			break;
		}

		MarkerCanvas->AddChild(NewMarkerWidget);
		MarkerWidgets.Add(NewMarkerWidget);
	}
}

void UProtoWorldCompass::ClearMarkerWidgets()
{
	for (UProtoWorldCompassMarker* MarkerWidget : MarkerWidgets)
	{
		if (IsValid(MarkerWidget))
		{
			MarkerWidget->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}

void UProtoWorldCompass::HideDirectionTexts()
{
	if (IsValid(NorthText))
	{
		NorthText->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (IsValid(SouthText))
	{
		SouthText->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (IsValid(EastText))
	{
		EastText->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (IsValid(WestText))
	{
		WestText->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UProtoWorldCompass::RefreshDirectionTexts(const UProtoCompassComponent* CompassComponent)
{
	const AActor* CompassOwner = IsValid(CompassComponent) ? CompassComponent->GetOwner() : nullptr;
	if (!IsValid(CompassOwner))
	{
		return;
	}

	const float PlayerYaw = CompassOwner->GetActorRotation().Yaw;
	const float CompassHalfAngle = CompassComponent->GetCompassHalfAngle();

	// Unreal yaw points east at 0 degrees: E=0, N=90, W=180, S=-90.
	RefreshDirectionText(NorthText, FText::FromString(TEXT("N")), 90.f, PlayerYaw, CompassHalfAngle);
	RefreshDirectionText(SouthText, FText::FromString(TEXT("S")), -90.f, PlayerYaw, CompassHalfAngle);
	RefreshDirectionText(EastText, FText::FromString(TEXT("E")), 0.f, PlayerYaw, CompassHalfAngle);
	RefreshDirectionText(WestText, FText::FromString(TEXT("W")), 180.f, PlayerYaw, CompassHalfAngle);
}

void UProtoWorldCompass::RefreshDirectionText(UTextBlock* DirectionText, const FText& DisplayText, float CardinalYaw, float PlayerYaw, float CompassHalfAngle)
{
	if (!IsValid(DirectionText))
	{
		return;
	}

	if (CompassHalfAngle <= 0.f)
	{
		DirectionText->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	const float DeltaYaw = FMath::FindDeltaAngleDegrees(PlayerYaw, CardinalYaw);
	if (FMath::Abs(DeltaYaw) > CompassHalfAngle)
	{
		DirectionText->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	const float NormalizedOffset = FMath::Clamp(DeltaYaw / CompassHalfAngle, -1.f, 1.f);
	const float DirectionX = (CompassWidth * 0.5f) + (NormalizedOffset * CompassWidth * 0.5f) - (DirectionTextSize.X * 0.5f);

	DirectionText->SetText(DisplayText);
	DirectionText->SetVisibility(ESlateVisibility::HitTestInvisible);

	if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(DirectionText->Slot))
	{
		CanvasSlot->SetPosition(FVector2D(DirectionX, DirectionTextY));
		CanvasSlot->SetSize(DirectionTextSize);
		CanvasSlot->SetAutoSize(false);
	}
}
