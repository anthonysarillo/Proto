// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ProtoNonPlayerData.generated.h"

class UProtoAppearanceData;
class UProtoContactableData;
class UProtoConversationData;
class UProtoEnemyData;
class UProtoVendorData;

UCLASS(BlueprintType)
class PROTO_API UProtoNonPlayerData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer")
	FName NonPlayerId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Core")
	TObjectPtr<UProtoEnemyData> EnemyData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Core")
	TObjectPtr<UProtoAppearanceData> AppearanceData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Interaction")
	TObjectPtr<UProtoContactableData> ContactableData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Conversation")
	TObjectPtr<UProtoConversationData> ConversationData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Vendor")
	TObjectPtr<UProtoVendorData> VendorData = nullptr;
};
