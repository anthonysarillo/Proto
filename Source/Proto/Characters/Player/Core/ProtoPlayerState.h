// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "ProtoPlayerState.generated.h"

class UProtoProgressionComponent;
class UProtoConditionComponent;
class UProtoHumanComponent;
class UProtoPerkComponent;
class UProtoTalentComponent;

UCLASS()
class PROTO_API AProtoPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AProtoPlayerState();

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoProgressionComponent* GetProgressionComponent() const { return ProgressionComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoConditionComponent* GetConditionComponent() const { return ConditionComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoHumanComponent* GetHumanComponent() const { return HumanComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoTalentComponent* GetTalentComponent() const { return TalentComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoPerkComponent* GetPerkComponent() const { return PerkComponent; }

	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoProgressionComponent> ProgressionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoConditionComponent> ConditionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoHumanComponent> HumanComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoTalentComponent> TalentComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoPerkComponent> PerkComponent;
};
