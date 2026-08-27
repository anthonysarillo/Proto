// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/Components/ProtoCompassComponent.h"
#include "ProtoWorldCompass.generated.h"

class UCanvasPanel;
class UImage;
class UProtoCompassComponent;

UCLASS()
class PROTO_API UProtoWorldCompassMarker : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|UI|Compass")
	void SetMarkerViewData(const FProtoCompassMarkerViewData& NewMarkerViewData, bool bBlinkVisible);

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> MarkerImage;
};

UCLASS()
class PROTO_API UProtoWorldCompass : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|UI|Compass")
	void RefreshCompass(UProtoCompassComponent* CompassComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Compass")
	void ClearCompass();

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCanvasPanel> MarkerCanvas;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|UI|Compass", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoWorldCompassMarker> CompassMarkerClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|UI|Compass", meta=(AllowPrivateAccess="true", ClampMin="1"))
	float CompassWidth = 600.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|UI|Compass", meta=(AllowPrivateAccess="true"))
	FVector2D MarkerSize = FVector2D(16.f, 16.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|UI|Compass", meta=(AllowPrivateAccess="true", ClampMin="0.01"))
	float BlinkPeriod = 0.35f;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UProtoWorldCompassMarker>> MarkerWidgets;

	float RunningTime = 0.f;

	bool IsBlinkVisible() const;
	void EnsureMarkerWidgetCount(int32 DesiredCount);
};
