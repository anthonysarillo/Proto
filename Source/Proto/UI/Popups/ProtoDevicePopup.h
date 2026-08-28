// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "ProtoDevicePopup.generated.h"

class AProtoDeviceActor;
class AProtoPlayer;
class UButton;
class UProtoDeviceData;
class UProtoDeviceOptionEntry;
class UScrollBox;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoDevicePopupClosed);

UCLASS()
class PROTO_API UProtoDevicePopup : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Device")
	void OpenDevicePopup(AProtoDeviceActor* NewDeviceActor, UProtoDeviceData* NewDeviceData, AProtoPlayer* NewPlayer);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Device")
	void CloseDevicePopup();

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Device")
	FOnProtoDevicePopupClosed OnDevicePopupClosed;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> DeviceNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ScreenText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> OptionScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CloseButton;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Device", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoDeviceOptionEntry> OptionEntryClass;

	UPROPERTY(Transient)
	TObjectPtr<AProtoDeviceActor> DeviceActor;

	UPROPERTY(Transient)
	TObjectPtr<UProtoDeviceData> DeviceData;

	UPROPERTY(Transient)
	TObjectPtr<AProtoPlayer> Player;

	UFUNCTION()
	void HandleCloseClicked();

	UFUNCTION()
	void HandleOptionClicked(FName OptionId);

	void RebuildOptions();
	bool MeetsOptionRequirements(const struct FProtoDeviceOption& Option, FText& OutRequirementText, FText& OutFailureText) const;
	void ApplyOption(const struct FProtoDeviceOption& Option);
	FText GetHumanAttributeText(EProtoHumanAttribute HumanAttribute) const;
};
