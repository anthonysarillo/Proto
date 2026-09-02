// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/Components/ProtoCompassComponent.h"
#include "Styling/SlateBrush.h"
#include "ProtoWorldCompass.generated.h"

class UCanvasPanel;
class UImage;
class UProtoCompassComponent;
class UTextBlock;

UCLASS()
class PROTO_API UProtoWorldCompassMarker : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Compass")
	void SetMarkerViewData(const FProtoCompassMarkerViewData& NewMarkerViewData, bool bBlinkVisible);

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|UI|Compass", meta=(DisplayName="On Marker View Data Set"))
	void K2_OnMarkerViewDataSet(const FProtoCompassMarkerViewData& MarkerViewData, bool bBlinkVisible);

private:
	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UImage> MarkerImage;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UImage>> MarkerStyleImages;

	TMap<TWeakObjectPtr<UImage>, FSlateBrush> MarkerImageBaseBrushes;

	FLinearColor LastAppliedMarkerColor = FLinearColor::Transparent;
	bool bLastAppliedUseMarkerColor = false;
	bool bLastAppliedHollow = false;
	bool bHasAppliedMarkerStyle = false;

	void CacheMarkerStyleImages();
	void ApplyMarkerStyleToImages(FLinearColor MarkerColor, bool bUseMarkerColor, bool bHollow);
	void ApplyMarkerStyleToImage(UImage* ImageWidget, FLinearColor MarkerColor, bool bUseMarkerColor, bool bHollow);
	FSlateBrush GetOrCacheMarkerImageBaseBrush(UImage* ImageWidget);
};

UCLASS()
class PROTO_API UProtoWorldCompass : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Compass")
	void RefreshCompass(UProtoCompassComponent* CompassComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Compass")
	void ClearCompass();

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCanvasPanel> MarkerCanvas;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> NorthText;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UWidget> NorthBorder;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> SouthText;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UWidget> SouthBorder;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> EastText;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UWidget> EastBorder;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> WestText;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UWidget> WestBorder;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|UI|Compass", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoWorldCompassMarker> CompassMarkerClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|UI|Compass", meta=(AllowPrivateAccess="true", ClampMin="1"))
	float CompassWidth = 600.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|UI|Compass", meta=(AllowPrivateAccess="true"))
	FVector2D MarkerSize = FVector2D(16.f, 16.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|UI|Compass", meta=(AllowPrivateAccess="true"))
	float MarkerY = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|UI|Compass", meta=(AllowPrivateAccess="true"))
	FVector2D DirectionTextSize = FVector2D(24.f, 24.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|UI|Compass", meta=(AllowPrivateAccess="true"))
	float DirectionTextY = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|UI|Compass", meta=(AllowPrivateAccess="true", ClampMin="0.01"))
	float BlinkPeriod = 0.35f;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UProtoWorldCompassMarker>> MarkerWidgets;

	UPROPERTY(Transient)
	TArray<FVector2D> LastMarkerPositions;

	UPROPERTY(Transient)
	TArray<FVector2D> LastMarkerSizes;

	bool IsBlinkVisible() const;
	float GetEffectiveCompassWidth() const;
	void EnsureMarkerWidgetCount(int32 DesiredCount);
	void EnsureDirectionTextWidgets();
	UTextBlock* EnsureDirectionTextWidget(UTextBlock* ExistingText, FName RuntimeWidgetName, const FText& DisplayText);
	void ClearMarkerWidgets();
	void HideDirectionTexts();
	void RefreshDirectionTexts(const UProtoCompassComponent* CompassComponent);
	void RefreshDirectionText(UTextBlock* DirectionText, UWidget* DirectionWidget, const FText& DisplayText, float CardinalYaw, float PlayerYaw, float CompassHalfAngle);
	void SetCompassChildPosition(UWidget* ChildWidget, const FVector2D& Position, const FVector2D& Size) const;
	bool ShouldUpdateMarkerSlot(int32 MarkerIndex, const FVector2D& Position, const FVector2D& Size);
};
