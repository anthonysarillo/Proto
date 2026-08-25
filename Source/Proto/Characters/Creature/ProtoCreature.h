// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/ProtoCharacter.h"
#include "ProtoCreature.generated.h"

class UProtoContactableComponent;
class UProtoBehaviorData;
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

protected:
	UFUNCTION(BlueprintImplementableEvent, Category="Proto|Creature|Death")
	void K2_OnCreatureDied(AActor* DeathInstigator);

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Creature|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Creature|Data", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoEnemyData> EnemyData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Creature|Data", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoBehaviorData> BehaviorData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Creature|Contact", meta=(AllowPrivateAccess="true"))
	bool bAllowContact = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Creature|Death", meta=(AllowPrivateAccess="true"))
	bool bStopControllerMovementOnDeath = true;
};
