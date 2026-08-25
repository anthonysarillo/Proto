// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoCharacterCreationTalentEntry.generated.h"

class UButton;
class UImage;
class UProtoTalentData;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoCharacterCreationTalentEntryClicked, UProtoTalentData*, TalentData);

UCLASS()
class PROTO_API UProtoCharacterCreationTalentEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|CharacterCreation")
	void SetTalentEntry(UProtoTalentData* NewTalentData, bool bSelected);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|CharacterCreation")
	FOnProtoCharacterCreationTalentEntryClicked OnTalentEntryClicked;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> EntryButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> SelectedImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TalentNameText;

	UPROPERTY(Transient)
	TObjectPtr<UProtoTalentData> TalentData;

	UFUNCTION()
	void HandleEntryButtonClicked();
};
