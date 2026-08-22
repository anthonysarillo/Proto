// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameplayEffectTypes.h"
#include "GameFramework/Character.h"
#include "ProtoCharacter.generated.h"

class AProtoPlayerController;
class AProtoCharacter;
class AActor;
class UGameplayAbility;
class UProtoAbilitySystemComponent;
class UProtoAttributeSet;
class UProtoEquipmentComponent;
class UProtoInventoryComponent;
class UProtoWeaponData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FProtoCharacterDiedSignature, AProtoCharacter*, DeadCharacter);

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

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Death")
	virtual void Die(AActor* DeathInstigator = nullptr);

	UFUNCTION(BlueprintPure, Category="Proto|Character|Death")
	bool IsDead() const { return bIsDead; }

	UPROPERTY(BlueprintAssignable, Category="Proto|Character|Death")
	FProtoCharacterDiedSignature OnDied;

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Components")
	UProtoEquipmentComponent* GetEquipmentComponent() const { return EquipmentComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Components")
	UProtoInventoryComponent* GetInventoryComponent() const { return InventoryComponent; }

	virtual void HandleEquippedWeaponChanged(UProtoWeaponData* NewWeaponData);
	virtual bool IsWeaponReadyVisualActive() const;
	virtual void HandleBackpackChanged(float Backpack, float BackpackMax);

protected:

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Character|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoEquipmentComponent> EquipmentComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Character|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoInventoryComponent> InventoryComponent;

	UPROPERTY(VisibleDefaultsOnly, Category="Proto|GAS")
	TObjectPtr<UProtoAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY(VisibleDefaultsOnly, Category="Proto|GAS|Attributes")
	TObjectPtr<UProtoAttributeSet> AttributeSet;
	
	UPROPERTY(EditDefaultsOnly, Category="Proto|GAS|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> Abilities;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Character|Death", meta=(AllowPrivateAccess="true"))
	bool bIsDead = false;

	FDelegateHandle HealthChangedHandle;
	
	void GiveAbilities();
	void BindDeathDelegates();
	void UnbindDeathDelegates();
	void HandleHealthChanged(const FOnAttributeChangeData& ChangeData);
	
	
};
