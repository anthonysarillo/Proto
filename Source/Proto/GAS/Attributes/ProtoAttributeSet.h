// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "ProtoAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

UCLASS()
class PROTO_API UProtoAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:
	UProtoAttributeSet();
	
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	
	UPROPERTY(BlueprintReadOnly, Category="Proto|Attributes|Health")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(ThisClass, Health)

	UPROPERTY(BlueprintReadOnly, Category="Proto|Attributes|Health")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(ThisClass, MaxHealth)

	UPROPERTY(BlueprintReadOnly, Category="Proto|Attributes|Defense")
	FGameplayAttributeData DamageResistance;
	ATTRIBUTE_ACCESSORS(ThisClass, DamageResistance)

	UPROPERTY(BlueprintReadOnly, Category="Proto|Attributes|Defense")
	FGameplayAttributeData DamageThreshold;
	ATTRIBUTE_ACCESSORS(ThisClass, DamageThreshold)

	UPROPERTY(BlueprintReadOnly, Category="Proto|Attributes|Combat")
	FGameplayAttributeData CriticalChance;
	ATTRIBUTE_ACCESSORS(ThisClass, CriticalChance)

	UPROPERTY(BlueprintReadOnly, Category="Proto|Attributes|Combat")
	FGameplayAttributeData UnarmedDamage;
	ATTRIBUTE_ACCESSORS(ThisClass, UnarmedDamage)

	UPROPERTY(BlueprintReadOnly, Category="Proto|Attributes|Combat")
	FGameplayAttributeData MeleeDamage;
	ATTRIBUTE_ACCESSORS(ThisClass, MeleeDamage)
	
private:
	void ClampHealth();
	void ClampCombatStats();
};
