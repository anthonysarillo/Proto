// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Data/Items/ProtoItemData.h"
#include "Types/ProtoItemTypes.h"
#include "ProtoCollectibleData.generated.h"

class USoundBase;
class AProtoReadableActor;
class UProtoCraftingSpecData;

UCLASS(BlueprintType)
class PROTO_API UProtoCollectibleData : public UProtoItemData
{
	GENERATED_BODY()

public:
	UProtoCollectibleData();

	virtual TArray<FText> ValidateData() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Collectible")
	EProtoCollectibleItemType CollectibleItemType = EProtoCollectibleItemType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Collectible|Readable")
	FText ReadableTitle;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Collectible|Readable", meta=(MultiLine="true"))
	FText ReadableBody;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Collectible|Readable")
	TSubclassOf<AProtoReadableActor> ReadableActorClass = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Collectible|Audio")
	TObjectPtr<USoundBase> AudioLogSound = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Collectible|Spec")
	TObjectPtr<UProtoCraftingSpecData> CraftingSpecData = nullptr;

	UFUNCTION(BlueprintPure, Category="Proto|Collectible")
	bool IsReadable() const;

	UFUNCTION(BlueprintPure, Category="Proto|Collectible")
	bool IsKey() const;

	UFUNCTION(BlueprintPure, Category="Proto|Collectible")
	bool IsQuestItem() const;
};
