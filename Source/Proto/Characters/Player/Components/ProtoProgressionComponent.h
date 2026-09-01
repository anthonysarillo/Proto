// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProtoProgressionComponent.generated.h"

USTRUCT(BlueprintType)
struct FProtoSavedProgressionState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Progression")
	int32 PlayerLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Progression")
	int32 CurrentExperience = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Progression")
	int32 TotalExperience = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnProtoProgressionChanged, int32, PlayerLevel, int32, CurrentExperience, int32, ExperienceToNextLevel);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnProtoPlayerLevelChanged, int32, OldLevel, int32, NewLevel);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoProgressionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoProgressionComponent();

	UPROPERTY(BlueprintAssignable, Category="Proto|Progression")
	FOnProtoProgressionChanged OnProgressionChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Progression")
	FOnProtoPlayerLevelChanged OnPlayerLevelChanged;

	UFUNCTION(BlueprintPure, Category="Proto|Progression")
	int32 GetPlayerLevel() const { return PlayerLevel; }

	UFUNCTION(BlueprintPure, Category="Proto|Progression")
	int32 GetCurrentExperience() const { return CurrentExperience; }

	UFUNCTION(BlueprintPure, Category="Proto|Progression")
	int32 GetTotalExperience() const { return TotalExperience; }

	UFUNCTION(BlueprintPure, Category="Proto|Progression")
	int32 GetExperienceToNextLevel() const;

	UFUNCTION(BlueprintPure, Category="Proto|Progression")
	int32 GetExperienceRequiredForCurrentLevel() const;

	UFUNCTION(BlueprintPure, Category="Proto|Progression")
	int32 GetMaxPlayerLevel() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Progression")
	void AddExperience(int32 ExperienceAmount);

	UFUNCTION(BlueprintCallable, Category="Proto|Progression")
	void GrantLevels(int32 LevelCount);

	UFUNCTION(BlueprintPure, Category="Proto|Progression")
	int32 CalculateExperienceGain(int32 ExperienceAmount) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Progression")
	void SetProgressionState(int32 NewPlayerLevel, int32 NewCurrentExperience, int32 NewTotalExperience);

	UFUNCTION(BlueprintCallable, Category="Proto|Progression")
	FProtoSavedProgressionState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Progression")
	void ApplySaveData(const FProtoSavedProgressionState& SaveData);

private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Progression", meta=(AllowPrivateAccess="true", ClampMin="1"))
	int32 PlayerLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Progression", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 CurrentExperience = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Progression", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 TotalExperience = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Progression", meta=(AllowPrivateAccess="true"))
	TArray<int32> ExperienceRequiredByLevel =
	{
		0,
		200,
		550,
		1050,
		1700,
		2500,
		3450,
		4550,
		5800,
		7200,
		8750,
		10450,
		12300,
		14300,
		16450,
		18750,
		21200,
		23800,
		26550,
		29450
	};

	void ProcessLevelUps();
	void BroadcastProgressionChanged();
	int32 GetExperienceRequiredForLevel(int32 Level) const;
};
