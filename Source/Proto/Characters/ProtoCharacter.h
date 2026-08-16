// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameplayEffectTypes.h"
#include "GameFramework/Character.h"
#include "ProtoCharacter.generated.h"

class AProtoPlayerController;
class AActor;
class UGameplayAbility;
class UProtoAbilitySystemComponent;
class UProtoAttributeSet;

UCLASS(Abstract)
class PROTO_API AProtoCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AProtoCharacter();
	virtual void PostInitializeComponents() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	UFUNCTION(BlueprintCallable, Category="Proto|Character")
	UProtoAttributeSet* GetAttributeSet() const { return AttributeSet; }
	
	UFUNCTION(BlueprintCallable, Category="Proto|Character")
	AProtoPlayerController* GetProtoPlayerController() const;

protected:

private:
	UPROPERTY(VisibleDefaultsOnly, Category="Proto|GAS")
	TObjectPtr<UProtoAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY(VisibleDefaultsOnly, Category="Proto|GAS|Attributes")
	TObjectPtr<UProtoAttributeSet> AttributeSet;
	
	UPROPERTY(EditDefaultsOnly, Category="Proto|GAS|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> Abilities;
	
	void GiveAbilities();
	
	
};
