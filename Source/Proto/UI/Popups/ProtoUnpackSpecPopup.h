// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoUnpackSpecPopup.generated.h"

class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoUnpackSpecPopupAction);

UCLASS()
class PROTO_API UProtoUnpackSpecPopup : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Spec")
	void ConfigurePopup(const FText& SpecName);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Spec")
	FText UnpackButtonLabel = NSLOCTEXT("ProtoUnpackSpecPopup", "UnpackButtonLabel", "Unpack");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Spec")
	FText CancelButtonLabel = NSLOCTEXT("ProtoUnpackSpecPopup", "CancelButtonLabel", "Cancel");

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Spec")
	FOnProtoUnpackSpecPopupAction OnUnpackSelected;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Spec")
	FOnProtoUnpackSpecPopupAction OnCanceledSelected;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> MessageText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> UnpackButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> UnpackButtonText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CancelButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> CancelButtonText;

	UFUNCTION()
	void HandleUnpackClicked();

	UFUNCTION()
	void HandleCancelClicked();
};
