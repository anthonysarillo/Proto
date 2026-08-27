// Sarillo Creative Co.


#include "ProtoWorldCompass.h"

#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"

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
	if (!IsValid(MarkerCanvas) || !IsValid(CompassComponent) || !IsValid(CompassMarkerClass))
	{
		ClearCompass();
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
	for (UProtoWorldCompassMarker* MarkerWidget : MarkerWidgets)
	{
		if (IsValid(MarkerWidget))
		{
			MarkerWidget->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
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
