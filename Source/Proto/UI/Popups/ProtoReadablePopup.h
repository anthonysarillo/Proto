// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoReadablePopup.generated.h"

class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoReadablePopupClosed);

UCLASS()
class PROTO_API UProtoReadablePopup : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Popup")
	void ConfigureReadable(const FText& NewTitleText, const FText& NewBodyText);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoReadablePopupClosed OnReadableClosed;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TitleText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> BodyText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CloseButton;

	UFUNCTION()
	void HandleCloseButtonClicked();
};
