// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "ProtoActiveEffectComponent.generated.h"

class UProtoHumanComponent;
class UProtoProvisionData;
class UProtoTalentComponent;
class UProtoTalentData;

USTRUCT(BlueprintType)
struct FProtoActiveHumanEffect
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Active Effect")
	EProtoHumanAttribute HumanAttribute = EProtoHumanAttribute::Heart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Active Effect")
	int32 AppliedModifierDelta = 0;
};

USTRUCT(BlueprintType)
struct FProtoActiveTalentEffect
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Active Effect")
	TObjectPtr<UProtoTalentData> TalentData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Active Effect")
	int32 AppliedModifierDelta = 0;
};

USTRUCT(BlueprintType)
struct FProtoActiveEffect
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Active Effect")
	TObjectPtr<UProtoProvisionData> SourceProvisionData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Active Effect")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Active Effect", meta=(ClampMin="0"))
	float RemainingSeconds = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Active Effect")
	TArray<FProtoActiveHumanEffect> HumanEffects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Active Effect")
	TArray<FProtoActiveTalentEffect> TalentEffects;
};

USTRUCT(BlueprintType)
struct FProtoDependencyEffect
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Dependency")
	TObjectPtr<UProtoProvisionData> SourceProvisionData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Dependency")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Dependency", meta=(ClampMin="0"))
	float SecondsUntilWithdrawal = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Dependency")
	bool bWithdrawalActive = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Dependency")
	TArray<FProtoActiveHumanEffect> AppliedWithdrawalHumanEffects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Dependency")
	TArray<FProtoActiveTalentEffect> AppliedWithdrawalTalentEffects;
};

USTRUCT(BlueprintType)
struct FProtoSavedActiveEffect
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Active Effect")
	TSoftObjectPtr<UProtoProvisionData> SourceProvisionData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Active Effect", meta=(ClampMin="0"))
	float RemainingSeconds = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Active Effect")
	TArray<FProtoActiveHumanEffect> HumanEffects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Active Effect")
	TArray<FProtoActiveTalentEffect> TalentEffects;
};

USTRUCT(BlueprintType)
struct FProtoSavedDependencyEffect
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Dependency")
	TSoftObjectPtr<UProtoProvisionData> SourceProvisionData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Dependency", meta=(ClampMin="0"))
	float SecondsUntilWithdrawal = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Dependency")
	bool bWithdrawalActive = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Dependency")
	TArray<FProtoActiveHumanEffect> AppliedWithdrawalHumanEffects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Dependency")
	TArray<FProtoActiveTalentEffect> AppliedWithdrawalTalentEffects;
};

USTRUCT(BlueprintType)
struct FProtoSavedActiveEffectState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Active Effect")
	TArray<FProtoSavedActiveEffect> ActiveEffects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Dependency")
	TArray<FProtoSavedDependencyEffect> Dependencies;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoActiveEffectsChanged);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoActiveEffectComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoActiveEffectComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(BlueprintAssignable, Category="Proto|Active Effect")
	FOnProtoActiveEffectsChanged OnActiveEffectsChanged;

	UFUNCTION(BlueprintCallable, Category="Proto|Active Effect")
	void InitializeActiveEffectDependencies(UProtoHumanComponent* NewHumanComponent, UProtoTalentComponent* NewTalentComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|Active Effect")
	bool ApplyProvisionActiveEffect(UProtoProvisionData* ProvisionData);

	UFUNCTION(BlueprintCallable, Category="Proto|Dependency")
	void HandleProvisionConsumedForDependency(UProtoProvisionData* ProvisionData);

	UFUNCTION(BlueprintCallable, Category="Proto|Dependency")
	bool CureDependency(UProtoProvisionData* ProvisionData);

	UFUNCTION(BlueprintCallable, Category="Proto|Active Effect|Time")
	void AdvanceActiveEffectsSeconds(float Seconds);

	UFUNCTION(BlueprintCallable, Category="Proto|Active Effect")
	void ClearActiveEffects();

	UFUNCTION(BlueprintPure, Category="Proto|Active Effect")
	TArray<FProtoActiveEffect> GetActiveEffects() const { return ActiveEffects; }

	UFUNCTION(BlueprintPure, Category="Proto|Dependency")
	TArray<FProtoDependencyEffect> GetDependencies() const { return Dependencies; }

	UFUNCTION(BlueprintCallable, Category="Proto|Active Effect|Save")
	FProtoSavedActiveEffectState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Active Effect|Save")
	void ApplySaveData(const FProtoSavedActiveEffectState& SaveData);

private:
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Active Effect", meta=(AllowPrivateAccess="true"))
	TArray<FProtoActiveEffect> ActiveEffects;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Dependency", meta=(AllowPrivateAccess="true"))
	TArray<FProtoDependencyEffect> Dependencies;

	UPROPERTY(Transient)
	TObjectPtr<UProtoHumanComponent> HumanComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoTalentComponent> TalentComponent;

	void RemoveActiveEffectAt(int32 ActiveEffectIndex);
	bool ApplyProvisionActiveEffectWithDuration(UProtoProvisionData* ProvisionData, float RemainingSeconds);
	void ApplyActiveEffectModifiers(FProtoActiveEffect& ActiveEffect);
	void RemoveActiveEffectModifiers(const FProtoActiveEffect& ActiveEffect);
	int32 FindDependencyIndex(const UProtoProvisionData* ProvisionData) const;
	void ResetDependencyWithdrawal(FProtoDependencyEffect& Dependency);
	void ApplyWithdrawal(FProtoDependencyEffect& Dependency);
	void RemoveWithdrawal(FProtoDependencyEffect& Dependency);
	void UpdateActiveEffectTickEnabled();
	bool HasActiveEffectTimers() const;
};
