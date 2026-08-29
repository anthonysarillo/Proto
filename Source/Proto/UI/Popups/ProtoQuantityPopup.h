// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoQuantityPopup.generated.h"

class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoQuantityPopupConfirmed, int32, Quantity);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoQuantityPopupCanceled);

UCLASS()
class PROTO_API UProtoQuantityPopup : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Popup")
	void ConfigurePopup(const FText& NewTitleText, int32 NewMinimumQuantity, int32 NewMaximumQuantity, int32 NewStartingQuantity);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoQuantityPopupConfirmed OnConfirmed;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoQuantityPopupCanceled OnCanceled;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TitleText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuantityText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MinusButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> PlusButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ConfirmButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CancelButton;

	int32 MinimumQuantity = 1;
	int32 MaximumQuantity = 1;
	int32 CurrentQuantity = 1;

	void SetCurrentQuantity(int32 NewQuantity);
	void RefreshQuantityText();

	UFUNCTION()
	void HandleMinusButtonClicked();

	UFUNCTION()
	void HandlePlusButtonClicked();

	UFUNCTION()
	void HandleConfirmButtonClicked();

	UFUNCTION()
	void HandleCancelButtonClicked();
};
