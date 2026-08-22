// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProtoConditionComponent.generated.h"

USTRUCT(BlueprintType)
struct FProtoSavedConditionState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition")
	float Hunger = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition")
	float Thirst = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition")
	float Exhaustion = 0.f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnProtoConditionChanged, float, Hunger, float, Thirst, float, Exhaustion);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoConditionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoConditionComponent();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(BlueprintAssignable, Category="Proto|Condition")
	FOnProtoConditionChanged OnConditionChanged;

	UFUNCTION(BlueprintPure, Category="Proto|Condition")
	float GetHunger() const { return Hunger; }

	UFUNCTION(BlueprintPure, Category="Proto|Condition")
	float GetThirst() const { return Thirst; }

	UFUNCTION(BlueprintPure, Category="Proto|Condition")
	float GetExhaustion() const { return Exhaustion; }

	UFUNCTION(BlueprintPure, Category="Proto|Condition")
	float GetMaxConditionValue() const { return MaxConditionValue; }

	UFUNCTION(BlueprintCallable, Category="Proto|Condition")
	void AddHunger(float Amount);

	UFUNCTION(BlueprintCallable, Category="Proto|Condition")
	void AddThirst(float Amount);

	UFUNCTION(BlueprintCallable, Category="Proto|Condition")
	void AddExhaustion(float Amount);

	UFUNCTION(BlueprintCallable, Category="Proto|Condition")
	void SetConditionValues(float NewHunger, float NewThirst, float NewExhaustion);

	UFUNCTION(BlueprintCallable, Category="Proto|Condition")
	FProtoSavedConditionState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Condition")
	void ApplySaveData(const FProtoSavedConditionState& SaveData);

private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition", meta=(AllowPrivateAccess="true", ClampMin="1"))
	float MaxConditionValue = 1000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float Hunger = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float Thirst = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float Exhaustion = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Tick", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float HungerPerSecond = 0.05f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Tick", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float ThirstPerSecond = 0.075f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Tick", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float ExhaustionPerSecond = 0.035f;

	void ClampValues();
	void BroadcastConditionChanged();
};
