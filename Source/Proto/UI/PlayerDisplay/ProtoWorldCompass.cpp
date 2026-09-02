// Sarillo Creative Co.


#include "ProtoWorldCompass.h"

#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/Widget.h"

void UProtoWorldCompass::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	SetClipping(EWidgetClipping::ClipToBounds);
	if (IsValid(MarkerCanvas))
	{
		MarkerCanvas->SetClipping(EWidgetClipping::ClipToBounds);
	}

	EnsureDirectionTextWidgets();
}

void UProtoWorldCompassMarker::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	CacheMarkerStyleImages();
}

void UProtoWorldCompassMarker::SetMarkerViewData(const FProtoCompassMarkerViewData& NewMarkerViewData, bool bBlinkVisible)
{
	FLinearColor MarkerColor = NewMarkerViewData.MarkerColor;
	if (NewMarkerViewData.bBlink && !bBlinkVisible)
	{
		MarkerColor.A *= 0.2f;
	}

	SetVisibility(ESlateVisibility::HitTestInvisible);
	const bool bStyleChanged =
		!bHasAppliedMarkerStyle
		|| !LastAppliedMarkerColor.Equals(MarkerColor, 0.001f)
		|| bLastAppliedUseMarkerColor != NewMarkerViewData.bUseMarkerColor
		|| bLastAppliedHollow != NewMarkerViewData.bHollow;
	if (!bStyleChanged)
	{
		return;
	}

	K2_OnMarkerViewDataSet(NewMarkerViewData, bBlinkVisible);
	ApplyMarkerStyleToImages(MarkerColor, NewMarkerViewData.bUseMarkerColor, NewMarkerViewData.bHollow);
	LastAppliedMarkerColor = MarkerColor;
	bLastAppliedUseMarkerColor = NewMarkerViewData.bUseMarkerColor;
	bLastAppliedHollow = NewMarkerViewData.bHollow;
	bHasAppliedMarkerStyle = true;
}

void UProtoWorldCompassMarker::CacheMarkerStyleImages()
{
	MarkerStyleImages.Reset();

	if (IsValid(MarkerImage))
	{
		MarkerStyleImages.Add(MarkerImage);
	}

	if (!WidgetTree)
	{
		return;
	}

	WidgetTree->ForEachWidget([this](UWidget* Widget)
	{
		UImage* ImageWidget = Cast<UImage>(Widget);
		if (IsValid(ImageWidget) && ImageWidget != MarkerImage)
		{
			MarkerStyleImages.Add(ImageWidget);
		}
	});
}

void UProtoWorldCompassMarker::ApplyMarkerStyleToImages(FLinearColor MarkerColor, bool bUseMarkerColor, bool bHollow)
{
	if (MarkerStyleImages.IsEmpty())
	{
		CacheMarkerStyleImages();
	}

	for (UImage* ImageWidget : MarkerStyleImages)
	{
		ApplyMarkerStyleToImage(ImageWidget, MarkerColor, bUseMarkerColor, bHollow);
	}
}

void UProtoWorldCompassMarker::ApplyMarkerStyleToImage(UImage* ImageWidget, FLinearColor MarkerColor, bool bUseMarkerColor, bool bHollow)
{
	if (!IsValid(ImageWidget))
	{
		return;
	}

	FSlateBrush MarkerBrush = GetOrCacheMarkerImageBaseBrush(ImageWidget);
	const FLinearColor BaseFillColor = MarkerBrush.TintColor.GetSpecifiedColor();
	const FLinearColor BaseOutlineColor = MarkerBrush.OutlineSettings.Color.GetSpecifiedColor();
	const FLinearColor FillColor = bUseMarkerColor ? MarkerColor : BaseFillColor;
	const FLinearColor OutlineColor = bUseMarkerColor ? MarkerColor : BaseOutlineColor;
	const float FillAlpha = bHollow ? 0.f : BaseFillColor.A * MarkerColor.A;
	const float OutlineAlpha = FMath::Max(BaseOutlineColor.A, BaseFillColor.A) * MarkerColor.A;

	MarkerBrush.TintColor = FSlateColor(FLinearColor(FillColor.R, FillColor.G, FillColor.B, FillAlpha));
	if (bHollow)
	{
		MarkerBrush.OutlineSettings.Color = FSlateColor(FLinearColor(OutlineColor.R, OutlineColor.G, OutlineColor.B, OutlineAlpha));
	}

	ImageWidget->SetBrush(MarkerBrush);
	ImageWidget->SetColorAndOpacity(FLinearColor::White);
}

FSlateBrush UProtoWorldCompassMarker::GetOrCacheMarkerImageBaseBrush(UImage* ImageWidget)
{
	if (!IsValid(ImageWidget))
	{
		return FSlateBrush();
	}

	const TWeakObjectPtr<UImage> ImageKey(ImageWidget);
	if (const FSlateBrush* CachedBrush = MarkerImageBaseBrushes.Find(ImageKey))
	{
		return *CachedBrush;
	}

	const FSlateBrush BaseBrush = ImageWidget->GetBrush();
	MarkerImageBaseBrushes.Add(ImageKey, BaseBrush);
	return BaseBrush;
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
			const float EffectiveWidth = GetEffectiveCompassWidth();
			const float RawMarkerX = (EffectiveWidth * 0.5f) + (ViewData.NormalizedOffset * EffectiveWidth * 0.5f) - (MarkerSize.X * 0.5f);
			const float MarkerX = FMath::Clamp(RawMarkerX, 0.f, FMath::Max(0.f, EffectiveWidth - MarkerSize.X));
			const FVector2D NewMarkerPosition(MarkerX, MarkerY);
			if (ShouldUpdateMarkerSlot(MarkerIndex, NewMarkerPosition, MarkerSize))
			{
				CanvasSlot->SetPosition(NewMarkerPosition);
				CanvasSlot->SetSize(MarkerSize);
				CanvasSlot->SetAutoSize(false);
			}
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

	const UWorld* World = GetWorld();
	const float CurrentTime = IsValid(World) ? World->GetTimeSeconds() : 0.f;
	const int32 BlinkStep = FMath::FloorToInt(CurrentTime / BlinkPeriod);
	return BlinkStep % 2 == 0;
}

float UProtoWorldCompass::GetEffectiveCompassWidth() const
{
	if (IsValid(MarkerCanvas))
	{
		const float CachedWidth = MarkerCanvas->GetCachedGeometry().GetLocalSize().X;
		if (CachedWidth > 1.f)
		{
			return CachedWidth;
		}
	}

	const float CachedWidth = GetCachedGeometry().GetLocalSize().X;
	return CachedWidth > 1.f ? CachedWidth : CompassWidth;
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
		LastMarkerPositions.Add(FVector2D(FLT_MAX, FLT_MAX));
		LastMarkerSizes.Add(FVector2D(FLT_MAX, FLT_MAX));
	}
}

void UProtoWorldCompass::EnsureDirectionTextWidgets()
{
	NorthText = EnsureDirectionTextWidget(NorthText, TEXT("RuntimeNorthText"), FText::FromString(TEXT("N")));
	SouthText = EnsureDirectionTextWidget(SouthText, TEXT("RuntimeSouthText"), FText::FromString(TEXT("S")));
	EastText = EnsureDirectionTextWidget(EastText, TEXT("RuntimeEastText"), FText::FromString(TEXT("E")));
	WestText = EnsureDirectionTextWidget(WestText, TEXT("RuntimeWestText"), FText::FromString(TEXT("W")));
}

UTextBlock* UProtoWorldCompass::EnsureDirectionTextWidget(UTextBlock* ExistingText, FName RuntimeWidgetName, const FText& DisplayText)
{
	if (IsValid(ExistingText))
	{
		ExistingText->SetText(DisplayText);
		return ExistingText;
	}

	if (!IsValid(MarkerCanvas) || !WidgetTree)
	{
		return nullptr;
	}

	UTextBlock* RuntimeText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), RuntimeWidgetName);
	if (!IsValid(RuntimeText))
	{
		return nullptr;
	}

	RuntimeText->SetText(DisplayText);
	RuntimeText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	RuntimeText->SetJustification(ETextJustify::Center);
	RuntimeText->SetVisibility(ESlateVisibility::Collapsed);
	MarkerCanvas->AddChild(RuntimeText);
	return RuntimeText;
}

void UProtoWorldCompass::ClearMarkerWidgets()
{
	for (int32 MarkerIndex = 0; MarkerIndex < MarkerWidgets.Num(); ++MarkerIndex)
	{
		UProtoWorldCompassMarker* MarkerWidget = MarkerWidgets[MarkerIndex];
		if (IsValid(MarkerWidget))
		{
			MarkerWidget->SetVisibility(ESlateVisibility::Collapsed);
		}

		if (LastMarkerPositions.IsValidIndex(MarkerIndex))
		{
			LastMarkerPositions[MarkerIndex] = FVector2D(FLT_MAX, FLT_MAX);
		}
		if (LastMarkerSizes.IsValidIndex(MarkerIndex))
		{
			LastMarkerSizes[MarkerIndex] = FVector2D(FLT_MAX, FLT_MAX);
		}
	}
}

void UProtoWorldCompass::HideDirectionTexts()
{
	if (IsValid(NorthText))
	{
		NorthText->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (IsValid(NorthBorder))
	{
		NorthBorder->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (IsValid(SouthText))
	{
		SouthText->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (IsValid(SouthBorder))
	{
		SouthBorder->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (IsValid(EastText))
	{
		EastText->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (IsValid(EastBorder))
	{
		EastBorder->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (IsValid(WestText))
	{
		WestText->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (IsValid(WestBorder))
	{
		WestBorder->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UProtoWorldCompass::RefreshDirectionTexts(const UProtoCompassComponent* CompassComponent)
{
	EnsureDirectionTextWidgets();

	const AActor* CompassOwner = IsValid(CompassComponent) ? CompassComponent->GetOwner() : nullptr;
	if (!IsValid(CompassOwner))
	{
		return;
	}

	const float PlayerYaw = CompassOwner->GetActorRotation().Yaw;
	const float CompassHalfAngle = CompassComponent->GetCompassHalfAngle();

	// Unreal yaw points east at 0 degrees: E=0, N=90, W=180, S=-90.
	RefreshDirectionText(NorthText, NorthBorder, FText::FromString(TEXT("N")), 90.f, PlayerYaw, CompassHalfAngle);
	RefreshDirectionText(SouthText, SouthBorder, FText::FromString(TEXT("S")), -90.f, PlayerYaw, CompassHalfAngle);
	RefreshDirectionText(EastText, EastBorder, FText::FromString(TEXT("E")), 0.f, PlayerYaw, CompassHalfAngle);
	RefreshDirectionText(WestText, WestBorder, FText::FromString(TEXT("W")), 180.f, PlayerYaw, CompassHalfAngle);
}

void UProtoWorldCompass::RefreshDirectionText(UTextBlock* DirectionText, UWidget* DirectionWidget, const FText& DisplayText, float CardinalYaw, float PlayerYaw, float CompassHalfAngle)
{
	if (!IsValid(DirectionText))
	{
		return;
	}

	UWidget* WidgetToPosition = IsValid(DirectionWidget) ? DirectionWidget : DirectionText;

	if (CompassHalfAngle <= 0.f)
	{
		DirectionText->SetVisibility(ESlateVisibility::Collapsed);
		if (WidgetToPosition != DirectionText)
		{
			WidgetToPosition->SetVisibility(ESlateVisibility::Collapsed);
		}
		return;
	}

	const float DeltaYaw = FMath::FindDeltaAngleDegrees(PlayerYaw, CardinalYaw);
	if (FMath::Abs(DeltaYaw) > CompassHalfAngle)
	{
		DirectionText->SetVisibility(ESlateVisibility::Collapsed);
		if (WidgetToPosition != DirectionText)
		{
			WidgetToPosition->SetVisibility(ESlateVisibility::Collapsed);
		}
		return;
	}

	const float NormalizedOffset = FMath::Clamp(DeltaYaw / CompassHalfAngle, -1.f, 1.f);
	const float EffectiveWidth = GetEffectiveCompassWidth();
	const float RawDirectionX = (EffectiveWidth * 0.5f) + (NormalizedOffset * EffectiveWidth * 0.5f) - (DirectionTextSize.X * 0.5f);
	const float DirectionX = FMath::Clamp(RawDirectionX, 0.f, FMath::Max(0.f, EffectiveWidth - DirectionTextSize.X));

	DirectionText->SetText(DisplayText);
	DirectionText->SetVisibility(ESlateVisibility::HitTestInvisible);
	if (WidgetToPosition != DirectionText)
	{
		WidgetToPosition->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	SetCompassChildPosition(WidgetToPosition, FVector2D(DirectionX, DirectionTextY), DirectionTextSize);
}

void UProtoWorldCompass::SetCompassChildPosition(UWidget* ChildWidget, const FVector2D& Position, const FVector2D& Size) const
{
	if (!IsValid(ChildWidget))
	{
		return;
	}

	if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(ChildWidget->Slot))
	{
		CanvasSlot->SetPosition(Position);
		CanvasSlot->SetSize(Size);
		CanvasSlot->SetAutoSize(false);
	}
}

bool UProtoWorldCompass::ShouldUpdateMarkerSlot(int32 MarkerIndex, const FVector2D& Position, const FVector2D& Size)
{
	if (!LastMarkerPositions.IsValidIndex(MarkerIndex))
	{
		LastMarkerPositions.SetNum(MarkerIndex + 1);
	}
	if (!LastMarkerSizes.IsValidIndex(MarkerIndex))
	{
		LastMarkerSizes.SetNum(MarkerIndex + 1);
	}

	constexpr float PositionTolerance = 0.5f;
	const bool bPositionChanged = !LastMarkerPositions[MarkerIndex].Equals(Position, PositionTolerance);
	const bool bSizeChanged = !LastMarkerSizes[MarkerIndex].Equals(Size, PositionTolerance);
	if (!bPositionChanged && !bSizeChanged)
	{
		return false;
	}

	LastMarkerPositions[MarkerIndex] = Position;
	LastMarkerSizes[MarkerIndex] = Size;
	return true;
}
