// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/ProtoCharacter.h"
#include "ProtoNonPlayer.generated.h"

class UProtoContactableComponent;
class UProtoEnemyData;

UCLASS()
class PROTO_API AProtoNonPlayer : public AProtoCharacter
{
	GENERATED_BODY()

public:
	AProtoNonPlayer();

	virtual void Die(AActor* DeathInstigator = nullptr) override;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Components")
	UProtoContactableComponent* GetContactableComponent() const { return ContactableComponent; }

protected:
	UFUNCTION(BlueprintImplementableEvent, Category="Proto|NonPlayer|Death")
	void K2_OnNonPlayerDied(AActor* DeathInstigator);

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Challenge", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoEnemyData> EnemyData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Death", meta=(AllowPrivateAccess="true"))
	bool bDisableContactOnDeath = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Death", meta=(AllowPrivateAccess="true"))
	bool bStopControllerMovementOnDeath = true;
};
