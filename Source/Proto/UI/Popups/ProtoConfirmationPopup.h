// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoConfirmationPopup.generated.h"

class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoConfirmationPopupConfirmed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoConfirmationPopupCanceled);

UCLASS()
class PROTO_API UProtoConfirmationPopup : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Popup")
	void ConfigurePopup(const FText& NewMessageText, const FText& NewConfirmText, const FText& NewCancelText);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoConfirmationPopupConfirmed OnConfirmed;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoConfirmationPopupCanceled OnCanceled;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> MessageText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ConfirmButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ConfirmButtonText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CancelButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> CancelButtonText;

	UFUNCTION()
	void HandleConfirmButtonClicked();

	UFUNCTION()
	void HandleCancelButtonClicked();
};
