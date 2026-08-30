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
	float RemainingHours = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Active Effect")
	TArray<FProtoActiveHumanEffect> HumanEffects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Active Effect")
	TArray<FProtoActiveTalentEffect> TalentEffects;
};

USTRUCT(BlueprintType)
struct FProtoSavedActiveEffect
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Active Effect")
	TSoftObjectPtr<UProtoProvisionData> SourceProvisionData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Active Effect", meta=(ClampMin="0"))
	float RemainingHours = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Active Effect")
	TArray<FProtoActiveHumanEffect> HumanEffects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Active Effect")
	TArray<FProtoActiveTalentEffect> TalentEffects;
};

USTRUCT(BlueprintType)
struct FProtoSavedActiveEffectState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Active Effect")
	TArray<FProtoSavedActiveEffect> ActiveEffects;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoActiveEffectsChanged);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoActiveEffectComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoActiveEffectComponent();
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(BlueprintAssignable, Category="Proto|Active Effect")
	FOnProtoActiveEffectsChanged OnActiveEffectsChanged;

	UFUNCTION(BlueprintCallable, Category="Proto|Active Effect")
	void InitializeActiveEffectDependencies(UProtoHumanComponent* NewHumanComponent, UProtoTalentComponent* NewTalentComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|Active Effect")
	bool ApplyProvisionActiveEffect(UProtoProvisionData* ProvisionData);

	UFUNCTION(BlueprintCallable, Category="Proto|Active Effect|Time")
	void AdvanceActiveEffectsHours(float Hours);

	UFUNCTION(BlueprintCallable, Category="Proto|Active Effect")
	void ClearActiveEffects();

	UFUNCTION(BlueprintPure, Category="Proto|Active Effect")
	TArray<FProtoActiveEffect> GetActiveEffects() const { return ActiveEffects; }

	UFUNCTION(BlueprintCallable, Category="Proto|Active Effect|Save")
	FProtoSavedActiveEffectState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Active Effect|Save")
	void ApplySaveData(const FProtoSavedActiveEffectState& SaveData);

private:
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Active Effect", meta=(AllowPrivateAccess="true"))
	TArray<FProtoActiveEffect> ActiveEffects;

	UPROPERTY(Transient)
	TObjectPtr<UProtoHumanComponent> HumanComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoTalentComponent> TalentComponent;

	void RemoveActiveEffectAt(int32 ActiveEffectIndex);
	bool ApplyProvisionActiveEffectWithDuration(UProtoProvisionData* ProvisionData, float RemainingHours);
	void ApplyActiveEffectModifiers(FProtoActiveEffect& ActiveEffect);
	void RemoveActiveEffectModifiers(const FProtoActiveEffect& ActiveEffect);
};
