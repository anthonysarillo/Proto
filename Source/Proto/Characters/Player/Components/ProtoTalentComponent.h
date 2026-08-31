// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProtoTalentComponent.generated.h"

class UProtoHumanComponent;
class UProtoProgressionComponent;
class UProtoTalentData;

USTRUCT(BlueprintType)
struct FProtoTalentValue
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Talent")
	TObjectPtr<UProtoTalentData> TalentData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Talent", meta=(ClampMin="0", ClampMax="100"))
	int32 Value = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Talent")
	int32 Modifier = 0;
};

USTRUCT(BlueprintType)
struct FProtoSavedTalentValue
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Talent")
	TSoftObjectPtr<UProtoTalentData> TalentData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Talent")
	int32 Value = 0;
};

USTRUCT(BlueprintType)
struct FProtoSavedTalentState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Talent")
	TArray<FProtoSavedTalentValue> Talents;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Talent")
	int32 AvailableTalentPoints = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Talent")
	int32 AvailableSpecializedTalentPicks = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Talent")
	int32 SpecializedTalentBonus = 15;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Talent")
	int32 LastRewardedEvenLevel = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoTalentsChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoTalentPointsChanged, int32, AvailableTalentPoints);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoTalentComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoTalentComponent();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(BlueprintAssignable, Category="Proto|Talent")
	FOnProtoTalentsChanged OnTalentsChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Talent")
	FOnProtoTalentPointsChanged OnTalentPointsChanged;

	UFUNCTION(BlueprintCallable, Category="Proto|Talent")
	void InitializeTalentDependencies(UProtoProgressionComponent* NewProgressionComponent, UProtoHumanComponent* NewHumanComponent);

	UFUNCTION(BlueprintPure, Category="Proto|Talent")
	TArray<FProtoTalentValue> GetTalents() const { return Talents; }

	UFUNCTION(BlueprintPure, Category="Proto|Talent")
	int32 GetAvailableTalentPoints() const { return AvailableTalentPoints; }

	UFUNCTION(BlueprintPure, Category="Proto|Talent")
	int32 GetAvailableSpecializedTalentPicks() const { return AvailableSpecializedTalentPicks; }

	UFUNCTION(BlueprintPure, Category="Proto|Talent")
	int32 GetTalentValue(const UProtoTalentData* TalentData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Talent")
	int32 GetTalentModifier(const UProtoTalentData* TalentData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Talent")
	int32 GetTalentValueById(FName TalentId) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Talent")
	bool SpendTalentPoint(UProtoTalentData* TalentData);

	UFUNCTION(BlueprintCallable, Category="Proto|Talent")
	bool RefundTalentPoint(UProtoTalentData* TalentData);

	UFUNCTION(BlueprintCallable, Category="Proto|Talent")
	bool AddTalentValue(UProtoTalentData* TalentData, int32 Delta);

	UFUNCTION(BlueprintCallable, Category="Proto|Talent")
	bool SpecializeTalent(UProtoTalentData* TalentData);

	UFUNCTION(BlueprintCallable, Category="Proto|Talent")
	void AddSpecializedTalentPicks(int32 PickDelta, int32 NewSpecializedTalentBonus);

	UFUNCTION(BlueprintCallable, Category="Proto|Talent")
	bool AddTalentModifierDelta(UProtoTalentData* TalentData, int32 ModifierDelta);

	UFUNCTION(BlueprintCallable, Category="Proto|Talent")
	void ApplyCharacterCreationTagTalents(const TArray<UProtoTalentData*>& TagTalents);

	UFUNCTION(BlueprintCallable, Category="Proto|Talent")
	FProtoSavedTalentState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Talent")
	void ApplySaveData(const FProtoSavedTalentState& SaveData);

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Talent", meta=(AllowPrivateAccess="true"))
	TArray<FProtoTalentValue> Talents;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Talent", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 AvailableTalentPoints = 0;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Talent", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 AvailableSpecializedTalentPicks = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Talent", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 SpecializedTalentBonus = 15;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Talent", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 LastRewardedEvenLevel = 0;

	UPROPERTY(Transient)
	bool bHasAppliedRuntimeTalentState = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Talent|Character Creation", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 MaxTaggedTalents = 3;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Talent|Level Up", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 BaseTalentPointsPerEvenLevel = 5;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Talent|Level Up", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 TalentPointsPerAcumen = 1;

	UPROPERTY(Transient)
	TObjectPtr<UProtoProgressionComponent> ProgressionComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoHumanComponent> HumanComponent;

	UFUNCTION()
	void HandlePlayerLevelChanged(int32 OldLevel, int32 NewLevel);

	UFUNCTION()
	void HandleHumanAttributesChanged();

	void GrantTalentPointsForReachedEvenLevels(int32 OldLevel, int32 NewLevel);
	int32 CalculateTalentPointsForLevel(int32 Level) const;
	void SortTalents();
	int32 FindTalentIndex(const UProtoTalentData* TalentData) const;
	int32 CalculateHumanTalentModifier(const UProtoTalentData* TalentData, bool bUseRuntimeModifiersOnly) const;
	void EnsureConfiguredTalents();
	void BroadcastTalentStateChanged();
};
