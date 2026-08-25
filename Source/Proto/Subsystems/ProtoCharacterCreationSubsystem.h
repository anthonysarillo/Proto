// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "ProtoCharacterCreationSubsystem.generated.h"

class UProtoTalentData;
class UProtoAppearanceData;

UENUM(BlueprintType)
enum class EProtoCharacterSex : uint8
{
	None,
	Male,
	Female
};

UENUM(BlueprintType)
enum class EProtoCharacterRace : uint8
{
	None,
	AfricanAmerican,
	Asian,
	Caucasian,
	Hispanic
};

USTRUCT(BlueprintType)
struct FProtoCharacterCreationData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|CharacterCreation")
	FString CharacterName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|CharacterCreation")
	EProtoCharacterSex Sex = EProtoCharacterSex::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|CharacterCreation")
	EProtoCharacterRace Race = EProtoCharacterRace::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|CharacterCreation")
	TSoftObjectPtr<UProtoAppearanceData> AppearanceData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|CharacterCreation")
	FProtoSavedHumanState HumanState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|CharacterCreation")
	TArray<TSoftObjectPtr<UProtoTalentData>> TaggedTalents;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|CharacterCreation")
	FString CharacterId;
};

UCLASS()
class PROTO_API UProtoCharacterCreationSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|CharacterCreation")
	void SetPendingCharacterCreationData(const FProtoCharacterCreationData& NewCharacterCreationData);

	UFUNCTION(BlueprintPure, Category="Proto|CharacterCreation")
	bool HasPendingCharacterCreationData() const { return bHasPendingCharacterCreationData; }

	UFUNCTION(BlueprintCallable, Category="Proto|CharacterCreation")
	bool ConsumePendingCharacterCreationData(FProtoCharacterCreationData& OutCharacterCreationData);

	UFUNCTION(BlueprintPure, Category="Proto|CharacterCreation")
	static FString BuildCharacterIdFromName(const FString& CharacterName);

private:
	UPROPERTY(Transient)
	FProtoCharacterCreationData PendingCharacterCreationData;

	UPROPERTY(Transient)
	bool bHasPendingCharacterCreationData = false;
};
