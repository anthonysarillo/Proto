// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoBodyPartHealPopup.generated.h"

class UButton;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoBodyPartHealPopupFirstAidKit);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoBodyPartHealPopupMender);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoBodyPartHealPopupCanceled);

UCLASS()
class PROTO_API UProtoBodyPartHealPopup : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Popup")
	void ConfigurePopup(bool bCanUseFirstAidKit, bool bCanUseMender);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoBodyPartHealPopupFirstAidKit OnFirstAidKitSelected;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoBodyPartHealPopupMender OnMenderSelected;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoBodyPartHealPopupCanceled OnCanceledSelected;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> FirstAidKitButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MenderButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CancelButton;

	UFUNCTION()
	void HandleFirstAidKitButtonClicked();

	UFUNCTION()
	void HandleMenderButtonClicked();

	UFUNCTION()
	void HandleCancelButtonClicked();
};
