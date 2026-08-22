// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoTalentsMenu.generated.h"

class UProtoTalentComponent;
class UProtoTalentData;
class UProtoTalentEntry;
class UScrollBox;
class UTextBlock;

UCLASS()
class PROTO_API UProtoTalentsMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Talent")
	void SetTalentComponent(UProtoTalentComponent* NewTalentComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Talent")
	void RefreshTalents();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Talent")
	TSubclassOf<UProtoTalentEntry> TalentEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Talent|Entries")
	FMargin TalentEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Talent|Entries")
	TEnumAsByte<EHorizontalAlignment> TalentEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Talent|Entries")
	TEnumAsByte<EVerticalAlignment> TalentEntryVerticalAlignment = VAlign_Fill;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> AvailableTalentPointsText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> TalentScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TalentDescriptionText;

	UPROPERTY(Transient)
	TObjectPtr<UProtoTalentComponent> TalentComponent;

	UFUNCTION()
	void HandleTalentsChanged();

	UFUNCTION()
	void HandleTalentPointsChanged(int32 AvailableTalentPoints);

	UFUNCTION()
	void HandleTalentEntryHovered(UProtoTalentData* TalentData);

	UFUNCTION()
	void HandleTalentEntryPlusClicked(UProtoTalentData* TalentData);

	UFUNCTION()
	void HandleTalentEntryMinusClicked(UProtoTalentData* TalentData);

	void BindTalentComponent(UProtoTalentComponent* NewTalentComponent);
	void RefreshAvailableTalentPoints();
};
