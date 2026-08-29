// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "ProtoCrimeData.generated.h"

class UProtoEventData;
class UProtoTribeData;

UENUM(BlueprintType)
enum class EProtoCrimeWitnessReaction : uint8
{
	Ignore,
	Warn,
	Attack,
	Flee
};

UCLASS(BlueprintType)
class PROTO_API UProtoCrimeData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Crime|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime")
	FName CrimeId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime")
	FGameplayTag OwnerTribe;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime")
	TObjectPtr<UProtoTribeData> OwnerTribeData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|Witness", meta=(ClampMin="0"))
	float WitnessRadius = 1600.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|Witness")
	bool bRequiresLineOfSight = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|Witness")
	bool bAlertWitnesses = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|Theft")
	TObjectPtr<UProtoEventData> WitnessedTheftEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|Theft")
	TObjectPtr<UProtoEventData> UnwitnessedTheftEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|Theft")
	EProtoCrimeWitnessReaction TheftWitnessReaction = EProtoCrimeWitnessReaction::Warn;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|IllegalAccess")
	TObjectPtr<UProtoEventData> WitnessedIllegalAccessEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|IllegalAccess")
	TObjectPtr<UProtoEventData> UnwitnessedIllegalAccessEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|IllegalAccess")
	EProtoCrimeWitnessReaction IllegalAccessWitnessReaction = EProtoCrimeWitnessReaction::Warn;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|Assault")
	TObjectPtr<UProtoEventData> WitnessedAssaultEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|Assault")
	TObjectPtr<UProtoEventData> UnwitnessedAssaultEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|Assault")
	EProtoCrimeWitnessReaction AssaultWitnessReaction = EProtoCrimeWitnessReaction::Attack;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|Murder")
	TObjectPtr<UProtoEventData> WitnessedMurderEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|Murder")
	TObjectPtr<UProtoEventData> UnwitnessedMurderEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crime|Murder")
	EProtoCrimeWitnessReaction MurderWitnessReaction = EProtoCrimeWitnessReaction::Attack;
};
