// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/ProtoCharacter.h"
#include "ProtoNonPlayer.generated.h"

class UProtoContactableComponent;
class UProtoConversationComponent;
class UProtoEnemyData;
class UProtoAppearanceComponent;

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

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Challenge", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoEnemyData> EnemyData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Death", meta=(AllowPrivateAccess="true"))
	bool bStopControllerMovementOnDeath = true;

	void ApplyEnemyDataAppearance();
};
