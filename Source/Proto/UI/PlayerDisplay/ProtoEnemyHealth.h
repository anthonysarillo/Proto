// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayEffectTypes.h"
#include "ProtoEnemyHealth.generated.h"

class AProtoCharacter;
class UAbilitySystemComponent;
class UProgressBar;
class UTextBlock;

UCLASS()
class PROTO_API UProtoEnemyHealth : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|UI|EnemyHealth")
	void SetEnemyCharacter(AProtoCharacter* NewEnemyCharacter);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|EnemyHealth")
	void ClearEnemyCharacter();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|EnemyHealth")
	void RefreshEnemyHealth();

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> EnemyNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> EnemyHealthBar;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> EnemyCharacter;

	TWeakObjectPtr<UAbilitySystemComponent> BoundAbilitySystemComponent;
	FDelegateHandle HealthChangedHandle;
	FDelegateHandle MaxHealthChangedHandle;

	void BindHealthDelegates();
	void UnbindHealthDelegates();
	void HandleHealthChanged(const FOnAttributeChangeData& ChangeData);
	FText GetEnemyDisplayName() const;
};
