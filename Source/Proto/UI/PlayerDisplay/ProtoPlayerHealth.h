// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayEffectTypes.h"
#include "ProtoPlayerHealth.generated.h"

class AProtoPlayer;
class UAbilitySystemComponent;
class UProgressBar;

UCLASS()
class PROTO_API UProtoPlayerHealth : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerHealth")
	void SetOwningProtoPlayer(AProtoPlayer* NewOwningProtoPlayer);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerHealth")
	void RefreshPlayerHealth();

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> PlayerHealthBar;

	UPROPERTY(Transient)
	TObjectPtr<AProtoPlayer> OwningProtoPlayer;

	TWeakObjectPtr<UAbilitySystemComponent> BoundAbilitySystemComponent;
	FDelegateHandle HealthChangedHandle;
	FDelegateHandle MaxHealthChangedHandle;

	void BindHealthDelegates();
	void UnbindHealthDelegates();
	void HandleHealthChanged(const FOnAttributeChangeData& ChangeData);
};
