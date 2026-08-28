// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoDeviceOptionEntry.generated.h"

class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoDeviceOptionEntryClicked, FName, OptionId);

UCLASS()
class PROTO_API UProtoDeviceOptionEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Device")
	void SetDeviceOption(FName NewOptionId, const FText& NewOptionText, const FText& NewRequirementText, bool bNewCanUseOption, bool bNewUsed);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Device")
	FOnProtoDeviceOptionEntryClicked OnOptionClicked;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> OptionButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> OptionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> RequirementText;

	FName OptionId = NAME_None;

	UFUNCTION()
	void HandleOptionClicked();
};
