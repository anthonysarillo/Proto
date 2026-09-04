// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProtoHumanComponent.generated.h"

UENUM(BlueprintType)
enum class EProtoHumanAttribute : uint8
{
	Heart,
	Utility,
	Muscle,
	Acumen,
	Nerve
};

USTRUCT(BlueprintType)
struct FProtoHumanAttributeValue
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Human", meta=(ClampMin="1", ClampMax="10"))
	int32 BaseValue = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Human")
	int32 Modifier = 0;
};

USTRUCT(BlueprintType)
struct FProtoSavedHumanState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Human")
	FProtoHumanAttributeValue Heart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Human")
	FProtoHumanAttributeValue Utility;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Human")
	FProtoHumanAttributeValue Muscle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Human")
	FProtoHumanAttributeValue Acumen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Human")
	FProtoHumanAttributeValue Nerve;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoHumanAttributesChanged);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoHumanComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoHumanComponent();

	UPROPERTY(BlueprintAssignable, Category="Proto|Human")
	FOnProtoHumanAttributesChanged OnHumanAttributesChanged;

	UFUNCTION(BlueprintPure, Category="Proto|Human")
	int32 GetBaseValue(EProtoHumanAttribute HumanAttribute) const;

	UFUNCTION(BlueprintPure, Category="Proto|Human")
	int32 GetModifier(EProtoHumanAttribute HumanAttribute) const;

	UFUNCTION(BlueprintPure, Category="Proto|Human")
	int32 GetEffectiveValue(EProtoHumanAttribute HumanAttribute) const;

	UFUNCTION(BlueprintPure, Category="Proto|Human")
	static FText GetHumanAttributeDisplayName(EProtoHumanAttribute HumanAttribute);

	UFUNCTION(BlueprintCallable, Category="Proto|Human")
	void SetBaseValue(EProtoHumanAttribute HumanAttribute, int32 NewBaseValue);

	UFUNCTION(BlueprintCallable, Category="Proto|Human")
	void SetModifier(EProtoHumanAttribute HumanAttribute, int32 NewModifier);

	UFUNCTION(BlueprintCallable, Category="Proto|Human")
	void AddModifierDelta(EProtoHumanAttribute HumanAttribute, int32 ModifierDelta);

	UFUNCTION(BlueprintCallable, Category="Proto|Human")
	FProtoSavedHumanState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Human")
	void ApplySaveData(const FProtoSavedHumanState& SaveData);

private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Human", meta=(AllowPrivateAccess="true"))
	FProtoHumanAttributeValue Heart;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Human", meta=(AllowPrivateAccess="true"))
	FProtoHumanAttributeValue Utility;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Human", meta=(AllowPrivateAccess="true"))
	FProtoHumanAttributeValue Muscle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Human", meta=(AllowPrivateAccess="true"))
	FProtoHumanAttributeValue Acumen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Human", meta=(AllowPrivateAccess="true"))
	FProtoHumanAttributeValue Nerve;

	FProtoHumanAttributeValue& GetMutableAttributeValue(EProtoHumanAttribute HumanAttribute);
	const FProtoHumanAttributeValue& GetAttributeValue(EProtoHumanAttribute HumanAttribute) const;
	void ClampAttributeValue(FProtoHumanAttributeValue& AttributeValue) const;
	void ClampAllValues();
};
