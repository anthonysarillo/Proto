// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoControlsSettingsMenu.generated.h"

class UButton;
class UCheckBox;
class UProtoSettingsSubsystem;
class USlider;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoActionMappingRequested);

UCLASS()
class PROTO_API UProtoControlsSettingsMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Settings")
	FOnProtoActionMappingRequested OnActionMappingRequested;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCheckBox> InvertYCheckBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<USlider> MouseSensitivitySlider;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ActionMappingButton;

	UFUNCTION()
	void HandleInvertYChanged(bool bIsChecked);

	UFUNCTION()
	void HandleMouseSensitivityChanged(float Value);

	UFUNCTION()
	void HandleActionMappingClicked();

	UProtoSettingsSubsystem* GetSettingsSubsystem() const;
	void RefreshFromSettings();
};
