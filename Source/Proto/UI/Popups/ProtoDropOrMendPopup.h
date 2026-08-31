// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoDropOrMendPopup.generated.h"

class UButton;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoDropOrMendPopupDrop);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoDropOrMendPopupMend);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoDropOrMendPopupAddToSlot);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoDropOrMendPopupCanceled);

UCLASS()
class PROTO_API UProtoDropOrMendPopup : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Popup")
	void ConfigurePopup(bool bNewCanMend, bool bNewCanAddToSlot);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoDropOrMendPopupDrop OnDropSelected;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoDropOrMendPopupMend OnMendSelected;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoDropOrMendPopupAddToSlot OnAddToSlotSelected;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoDropOrMendPopupCanceled OnCanceledSelected;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> DropButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MendButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> AddToSlotButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CancelButton;

	UFUNCTION()
	void HandleDropButtonClicked();

	UFUNCTION()
	void HandleMendButtonClicked();

	UFUNCTION()
	void HandleAddToSlotButtonClicked();

	UFUNCTION()
	void HandleCancelButtonClicked();
};
