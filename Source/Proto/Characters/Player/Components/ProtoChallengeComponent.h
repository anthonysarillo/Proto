// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/Attributes/ProtoChallengeData.h"
#include "ProtoChallengeComponent.generated.h"

class UProtoChallengeData;
class UProtoPerkComponent;
class UProtoProgressionComponent;
class UProtoWeaponData;

USTRUCT(BlueprintType)
struct FProtoChallengeState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Challenge")
	TObjectPtr<UProtoChallengeData> ChallengeData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Challenge", meta=(ClampMin="0"))
	int32 CurrentAmount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Challenge", meta=(ClampMin="0"))
	int32 CompletedRank = 0;
};

USTRUCT(BlueprintType)
struct FProtoSavedChallengeStateValue
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Challenge")
	TSoftObjectPtr<UProtoChallengeData> ChallengeData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Challenge")
	int32 CurrentAmount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Challenge")
	int32 CompletedRank = 0;
};

USTRUCT(BlueprintType)
struct FProtoSavedChallengeState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Challenge")
	TArray<FProtoSavedChallengeStateValue> Challenges;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoChallengesChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoChallengeCompleted, UProtoChallengeData*, ChallengeData);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoChallengeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoChallengeComponent();
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintAssignable, Category="Proto|Challenge")
	FOnProtoChallengesChanged OnChallengesChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Challenge")
	FOnProtoChallengeCompleted OnChallengeCompleted;

	UFUNCTION(BlueprintCallable, Category="Proto|Challenge")
	void InitializeChallengeDependencies(UProtoProgressionComponent* NewProgressionComponent, UProtoPerkComponent* NewPerkComponent);

	const TArray<FProtoChallengeState>& GetChallenges() const { return Challenges; }

	UFUNCTION(BlueprintPure, Category="Proto|Challenge")
	int32 GetCompletedRank(const UProtoChallengeData* ChallengeData) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Challenge")
	void ReportKill(EProtoEnemyType EnemyTypeKilled, FName SpecificEnemyId, UProtoWeaponData* WeaponUsed);

	UFUNCTION(BlueprintCallable, Category="Proto|Challenge")
	void ReportDamage(EProtoBodyPart BodyPartDamaged, EProtoDamageType DamageType, int32 DamageAmount, UProtoWeaponData* WeaponUsed);

	UFUNCTION(BlueprintCallable, Category="Proto|Challenge")
	bool ReportOther(FName Requirement, int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category="Proto|Challenge")
	FProtoSavedChallengeState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Challenge")
	void ApplySaveData(const FProtoSavedChallengeState& SaveData);

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge", meta=(AllowPrivateAccess="true"))
	TArray<FProtoChallengeState> Challenges;

	UPROPERTY(Transient)
	TObjectPtr<UProtoProgressionComponent> ProgressionComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoPerkComponent> PerkComponent;

	void SortChallenges();
	int32 FindChallengeIndex(const UProtoChallengeData* ChallengeData) const;
	bool CanProgressChallenge(const FProtoChallengeState& ChallengeState) const;
	bool IsChallengeComplete(const FProtoChallengeState& ChallengeState) const;
	bool AddProgress(FProtoChallengeState& ChallengeState, int32 Amount);
	void CompleteChallenge(FProtoChallengeState& ChallengeState);
	void ApplyReward(const UProtoChallengeData* ChallengeData);
	void QueueGameplayPopupMessage(const FText& Message) const;
	void ShowExperiencePopup(int32 ExperienceGained, int32 PreviousPlayerLevel, int32 PreviousExperience, int32 PreviousExperienceRequiredForCurrentLevel, int32 PreviousExperienceRequiredForNextLevel) const;
};
