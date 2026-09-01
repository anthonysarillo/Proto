// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Types/ProtoCheckTypes.h"
#include "ProtoCraftingSpecData.generated.h"

class UProtoItemData;

USTRUCT(BlueprintType)
struct FProtoCraftingIngredient
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting", meta=(ClampMin="1"))
	int32 Quantity = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting")
	TObjectPtr<UProtoItemData> ItemData = nullptr;
};

UCLASS(BlueprintType)
class PROTO_API UProtoCraftingSpecData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting")
	FName SpecId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting", meta=(MultiLine="true"))
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting")
	TObjectPtr<UProtoItemData> CraftedItemData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting", meta=(ClampMin="1"))
	int32 CraftedQuantity = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting")
	TArray<FProtoCraftingIngredient> Ingredients;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting|Requirements")
	TArray<FProtoHumanCheck> HumanRequirements;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting|Requirements")
	TArray<FProtoTalentCheck> TalentRequirements;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting")
	bool bStartsUnlocked = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting|Inventory", meta=(MultiLine="true"))
	FText PackagedDescription = NSLOCTEXT("ProtoCraftingSpecData", "DefaultPackagedSpecDescription", "UNPACK this spec.");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting|Inventory", meta=(MultiLine="true"))
	FText UnpackedDescription;

	UFUNCTION(BlueprintPure, Category="Proto|Crafting|Validation")
	TArray<FText> ValidateData() const;

	UFUNCTION(BlueprintPure, Category="Proto|Crafting")
	FText MakeRecipeText() const;
};
