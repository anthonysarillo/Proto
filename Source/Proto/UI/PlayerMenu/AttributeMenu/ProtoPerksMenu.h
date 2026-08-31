// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoPerksMenu.generated.h"

class UProtoPerkComponent;
class UProtoPerkData;
class UProtoPerkEntry;
class UScrollBox;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoPerkHumanAttributePointGranted);

UCLASS()
class PROTO_API UProtoPerksMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Perk")
	void SetPerkComponent(UProtoPerkComponent* NewPerkComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Perk")
	void RefreshPerks();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Perk")
	TSubclassOf<UProtoPerkEntry> PerkEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Perk|Entries")
	FMargin PerkEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Perk|Entries")
	TEnumAsByte<EHorizontalAlignment> PerkEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Perk|Entries")
	TEnumAsByte<EVerticalAlignment> PerkEntryVerticalAlignment = VAlign_Fill;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Perk")
	FOnProtoPerkHumanAttributePointGranted OnHumanAttributePointGranted;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> AvailablePerkPointsText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> PerkScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> PerkDescriptionText;

	UPROPERTY(Transient)
	TObjectPtr<UProtoPerkComponent> PerkComponent;

	UFUNCTION()
	void HandlePerksChanged();

	UFUNCTION()
	void HandlePerkPointsChanged(int32 AvailablePerkPoints);

	UFUNCTION()
	void HandlePerkEntryClicked(UProtoPerkData* PerkData);

	UFUNCTION()
	void HandlePerkEntryHovered(UProtoPerkData* PerkData);

	void BindPerkComponent(UProtoPerkComponent* NewPerkComponent);
	void RefreshAvailablePerkPoints();
	FText MakeRequirementText(const UProtoPerkData* PerkData) const;
};
