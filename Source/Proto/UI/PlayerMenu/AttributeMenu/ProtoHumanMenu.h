// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "ProtoHumanMenu.generated.h"

class UProtoHumanAttributeEntry;
class UProtoPerkComponent;
class UTextBlock;

UCLASS()
class PROTO_API UProtoHumanMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Human")
	void SetHumanComponent(UProtoHumanComponent* NewHumanComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Human")
	void SetPerkComponent(UProtoPerkComponent* NewPerkComponent);

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoHumanAttributeEntry> HeartEntry;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoHumanAttributeEntry> UtilityEntry;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoHumanAttributeEntry> MuscleEntry;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoHumanAttributeEntry> AcumenEntry;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoHumanAttributeEntry> NerveEntry;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> AttributeDescriptionText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Human|Descriptions", meta=(AllowPrivateAccess="true"))
	FText HeartDescription = NSLOCTEXT("ProtoHumanMenu", "HeartDescription", "Heart affects health and unarmed resilience.");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Human|Descriptions", meta=(AllowPrivateAccess="true"))
	FText UtilityDescription = NSLOCTEXT("ProtoHumanMenu", "UtilityDescription", "Utility affects explosives, devices, and practical problem solving.");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Human|Descriptions", meta=(AllowPrivateAccess="true"))
	FText MuscleDescription = NSLOCTEXT("ProtoHumanMenu", "MuscleDescription", "Muscle affects melee power and whether heavy weapons can be used effectively.");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Human|Descriptions", meta=(AllowPrivateAccess="true"))
	FText AcumenDescription = NSLOCTEXT("ProtoHumanMenu", "AcumenDescription", "Acumen affects talent growth and technical understanding.");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Human|Descriptions", meta=(AllowPrivateAccess="true"))
	FText NerveDescription = NSLOCTEXT("ProtoHumanMenu", "NerveDescription", "Nerve affects critical chance and pressure checks.");

	UPROPERTY(Transient)
	TObjectPtr<UProtoHumanComponent> HumanComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoPerkComponent> PerkComponent;

	UFUNCTION()
	void HandleHumanAttributesChanged();

	UFUNCTION()
	void HandleHumanAttributeHovered(EProtoHumanAttribute HumanAttribute);

	UFUNCTION()
	void HandleHumanAttributePlusClicked(EProtoHumanAttribute HumanAttribute);

	UFUNCTION()
	void HandleHumanAttributePointsChanged(int32 AvailableHumanAttributePoints);

	void BindHumanComponent(UProtoHumanComponent* NewHumanComponent);
	void BindPerkComponent(UProtoPerkComponent* NewPerkComponent);
	void RefreshHumanEntries();
	void RefreshHumanEntry(UProtoHumanAttributeEntry* Entry, EProtoHumanAttribute HumanAttribute, const FText& DisplayName);
	FText GetDescriptionForAttribute(EProtoHumanAttribute HumanAttribute) const;
};
