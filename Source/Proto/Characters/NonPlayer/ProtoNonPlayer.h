// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/ProtoCharacter.h"
#include "ProtoNonPlayer.generated.h"

class UProtoContactableComponent;
class UProtoConversationComponent;
class UProtoEnemyData;
class UProtoAppearanceComponent;
class UProtoBehaviorData;
class UProtoNonPlayerData;
class UProtoVendorComponent;

UCLASS()
class PROTO_API AProtoNonPlayer : public AProtoCharacter
{
	GENERATED_BODY()

public:
	AProtoNonPlayer();

	virtual void Die(AActor* DeathInstigator = nullptr) override;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Components")
	UProtoContactableComponent* GetContactableComponent() const { return ContactableComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Components")
	UProtoConversationComponent* GetConversationComponent() const { return ConversationComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Components")
	UProtoAppearanceComponent* GetAppearanceComponent() const { return AppearanceComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Components")
	UProtoVendorComponent* GetVendorComponent() const { return VendorComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Data")
	UProtoNonPlayerData* GetNonPlayerData() const { return NonPlayerData; }

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Data")
	UProtoBehaviorData* GetBehaviorData() const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Data")
	UProtoEnemyData* GetEnemyData() const { return EnemyData; }

	virtual UProtoEnemyData* GetCombatEnemyData() const override { return EnemyData; }

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Save")
	FName GetWorldStateId() const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Save")
	FName GetConfiguredWorldStateId() const { return WorldStateId; }

	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Save")
	FProtoSavedCharacterActorState MakeNonPlayerSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Save")
	void ApplyNonPlayerSaveData(const FProtoSavedCharacterActorState& SaveData);

protected:
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|NonPlayer|Death")
	void K2_OnNonPlayerDied(AActor* DeathInstigator);

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoConversationComponent> ConversationComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceComponent> AppearanceComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoVendorComponent> VendorComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Data", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoNonPlayerData> NonPlayerData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Data", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoEnemyData> EnemyData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Death", meta=(AllowPrivateAccess="true"))
	bool bStopControllerMovementOnDeath = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Save", meta=(AllowPrivateAccess="true"))
	FName WorldStateId = NAME_None;

	UPROPERTY(Transient)
	bool bStartingPossessionsApplied = false;

	void ApplyNonPlayerData();
	void ApplyEnemyDataAppearance();
	void ApplyStartingPossessions();
	void RemoveNonLootableStartingPossessions();

	UFUNCTION()
	void HandleInventoryChanged();

	void RefreshDeadContactState();
};
