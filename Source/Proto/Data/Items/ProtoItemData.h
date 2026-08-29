// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Combat/ProtoDamageTypes.h"
#include "Engine/DataAsset.h"
#include "Types/ProtoItemTypes.h"
#include "ProtoItemData.generated.h"

class UStaticMesh;
class UTexture2D;
class AProtoWorldItem;

UCLASS(BlueprintType)
class PROTO_API UProtoItemData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Item|Validation")
	virtual TArray<FText> ValidateData() const;

	UFUNCTION(BlueprintPure, Category="Proto|Item")
	FText MakeContactDetailText() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Item")
	FName ItemId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Item")
	FText DisplayName = NSLOCTEXT("ProtoItem", "DefaultItemName", "Item");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Item")
	EProtoItemCategory ItemCategory = EProtoItemCategory::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Item")
	bool bCanDrop = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Item|Inventory")
	bool bShowInInventoryMenu = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Item", meta=(ClampMin="0"))
	float Weight = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Item", meta=(ClampMin="0"))
	int32 Value = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Item")
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Item|Effects")
	FProtoDamageModifierData DamageModifier;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Item|UI")
	TObjectPtr<UTexture2D> InventoryImage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Item|World")
	TObjectPtr<UStaticMesh> WorldMesh = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Item|World")
	TSubclassOf<AProtoWorldItem> WorldItemClass = nullptr;
};
