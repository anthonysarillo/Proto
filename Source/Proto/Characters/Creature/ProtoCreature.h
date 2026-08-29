// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/ProtoCharacter.h"
#include "ProtoCreature.generated.h"

class UProtoContactableComponent;
class UProtoBehaviorData;
class UProtoCreatureData;
class UProtoEnemyData;

UCLASS()
class PROTO_API AProtoCreature : public AProtoCharacter
{
	GENERATED_BODY()

public:
	AProtoCreature();

	virtual void BeginPlay() override;
	virtual void Die(AActor* DeathInstigator = nullptr) override;

	UFUNCTION(BlueprintPure, Category="Proto|Creature|Components")
	UProtoContactableComponent* GetContactableComponent() const { return ContactableComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|Creature|Data")
	UProtoBehaviorData* GetBehaviorData() const { return BehaviorData; }

	UFUNCTION(BlueprintPure, Category="Proto|Creature|Data")
	UProtoCreatureData* GetCreatureData() const { return CreatureData; }

	virtual UProtoEnemyData* GetCombatEnemyData() const override { return EnemyData; }

	UFUNCTION(BlueprintPure, Category="Proto|Creature|Save")
	FName GetWorldStateId() const;

	UFUNCTION(BlueprintPure, Category="Proto|Creature|Save")
	FName GetConfiguredWorldStateId() const { return WorldStateId; }

	UFUNCTION(BlueprintCallable, Category="Proto|Creature|Save")
	FProtoSavedCharacterActorState MakeCreatureSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Creature|Save")
	void ApplyCreatureSaveData(const FProtoSavedCharacterActorState& SaveData);

protected:
	UFUNCTION(BlueprintImplementableEvent, Category="Proto|Creature|Death")
	void K2_OnCreatureDied(AActor* DeathInstigator);

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Creature|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Creature|Data", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoCreatureData> CreatureData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Creature|Data|Overrides", meta=(AllowPrivateAccess="true", AdvancedDisplay))
	TObjectPtr<UProtoEnemyData> EnemyData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Creature|Data|Overrides", meta=(AllowPrivateAccess="true", AdvancedDisplay))
	TObjectPtr<UProtoBehaviorData> BehaviorData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Creature|Contact", meta=(AllowPrivateAccess="true", AdvancedDisplay))
	bool bAllowContact = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Creature|Death", meta=(AllowPrivateAccess="true"))
	bool bStopControllerMovementOnDeath = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Creature|Save", meta=(AllowPrivateAccess="true"))
	FName WorldStateId = NAME_None;

	void ApplyCreatureData();
	void ApplyStartingLoot();

	UFUNCTION()
	void HandleInventoryChanged();

	void RefreshDeadContactState();

	bool bStartingLootApplied = false;
};
