// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoGameplaySettingsMenu.generated.h"

class UCheckBox;
class UProtoSettingsSubsystem;

UCLASS()
class PROTO_API UProtoGameplaySettingsMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCheckBox> SaveOnSleepCheckBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCheckBox> SaveOnWaitCheckBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCheckBox> SaveOnTravelCheckBox;

	UFUNCTION()
	void HandleSaveOnSleepChanged(bool bIsChecked);

	UFUNCTION()
	void HandleSaveOnWaitChanged(bool bIsChecked);

	UFUNCTION()
	void HandleSaveOnTravelChanged(bool bIsChecked);

	UProtoSettingsSubsystem* GetSettingsSubsystem() const;
	void RefreshFromSettings();
};
