// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/Components/ProtoHonorComponent.h"
#include "ProtoHonorEntry.generated.h"

class UButton;
class UProtoTribeData;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoHonorEntryClicked, UProtoTribeData*, TribeData);

UCLASS()
class PROTO_API UProtoHonorEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Honor")
	void SetHonorEntry(UProtoTribeData* NewTribeData, int32 NewHonor, EProtoHonorStanding NewStanding);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Honor")
	FOnProtoHonorEntryClicked OnHonorEntryClicked;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> HonorEntryButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TribeNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> HonorValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> HonorStandingText;

	UPROPERTY(Transient)
	TObjectPtr<UProtoTribeData> TribeData;

	UFUNCTION()
	void HandleHonorEntryButtonClicked();
};
