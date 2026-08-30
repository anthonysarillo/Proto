// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoAddictionCurePopup.generated.h"

class UButton;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoAddictionCurePopupMend);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoAddictionCurePopupCanceled);

UCLASS()
class PROTO_API UProtoAddictionCurePopup : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoAddictionCurePopupMend OnMendSelected;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoAddictionCurePopupCanceled OnCanceledSelected;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MendButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CancelButton;

	UFUNCTION()
	void HandleMendButtonClicked();

	UFUNCTION()
	void HandleCancelButtonClicked();
};
