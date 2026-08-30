// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "Types/ProtoCheckTypes.h"
#include "ProtoAccessData.generated.h"

class UProtoEventData;
class UProtoItemData;
class UProtoTalentData;
class UProtoCrimeData;
class UProtoTribeData;

UENUM(BlueprintType)
enum class EProtoLockDifficulty : uint8
{
	None,
	Easy,
	Medium,
	Hard,
	Master
};

UCLASS(BlueprintType)
class PROTO_API UProtoAccessData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Access|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access")
	FName AccessId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access")
	FText DisplayName = NSLOCTEXT("ProtoAccess", "DefaultAccessName", "Access");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Lock")
	bool bStartsLocked = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Lock", meta=(EditCondition="bStartsLocked"))
	TObjectPtr<UProtoItemData> KeyItem = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Lock", meta=(EditCondition="bStartsLocked"))
	bool bCanBeLockpicked = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Lock", meta=(EditCondition="bStartsLocked && bCanBeLockpicked"))
	EProtoLockDifficulty LockDifficulty = EProtoLockDifficulty::Easy;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Lock", meta=(EditCondition="bStartsLocked && bCanBeLockpicked"))
	TObjectPtr<UProtoItemData> LockpickItem = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Lock", meta=(EditCondition="bStartsLocked && bCanBeLockpicked"))
	TObjectPtr<UProtoTalentData> LocksmithTalent = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Lock", meta=(EditCondition="bStartsLocked"))
	FText LockedMessage = NSLOCTEXT("ProtoAccess", "DefaultLockedMessage", "Locked.");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Checks")
	TArray<FProtoCheckRoute> AccessRoutes;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Checks|Legacy")
	bool bRequiresHumanCheck = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Checks|Legacy", meta=(EditCondition="bRequiresHumanCheck"))
	EProtoHumanAttribute RequiredHumanAttribute = EProtoHumanAttribute::Muscle;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Checks|Legacy", meta=(EditCondition="bRequiresHumanCheck", ClampMin="1", ClampMax="10"))
	int32 RequiredHumanValue = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Checks|Legacy")
	bool bRequiresTalentCheck = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Checks|Legacy", meta=(EditCondition="bRequiresTalentCheck"))
	TObjectPtr<UProtoTalentData> RequiredTalent = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Checks|Legacy", meta=(EditCondition="bRequiresTalentCheck", ClampMin="1", ClampMax="100"))
	int32 RequiredTalentValue = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Ownership")
	bool bOwned = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Ownership", meta=(EditCondition="bOwned"))
	FGameplayTag OwnerTribe;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Ownership", meta=(EditCondition="bOwned"))
	TObjectPtr<UProtoTribeData> OwnerTribeData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Ownership", meta=(EditCondition="bOwned"))
	FText IllegalActionText = NSLOCTEXT("ProtoAccess", "DefaultIllegalActionText", "Steal");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Ownership", meta=(EditCondition="bOwned"))
	FText IllegalPromptDetailText = NSLOCTEXT("ProtoAccess", "DefaultIllegalPromptDetailText", "Owned");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Events")
	TObjectPtr<UProtoEventData> EventToRecordOnUnlock = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Events")
	TObjectPtr<UProtoEventData> EventToRecordOnIllegalAccess = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Crime", meta=(EditCondition="bOwned"))
	TObjectPtr<UProtoCrimeData> CrimeData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Crime", meta=(EditCondition="bOwned"))
	TObjectPtr<UProtoEventData> WitnessedCrimeEvent = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Crime", meta=(EditCondition="bOwned"))
	TObjectPtr<UProtoEventData> UnwitnessedCrimeEvent = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Crime", meta=(EditCondition="bOwned", ClampMin="0"))
	float CrimeWitnessRadius = 1600.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Crime", meta=(EditCondition="bOwned"))
	bool bCrimeRequiresLineOfSight = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Access|Crime", meta=(EditCondition="bOwned"))
	bool bAlertWitnessesOnCrime = true;
};
