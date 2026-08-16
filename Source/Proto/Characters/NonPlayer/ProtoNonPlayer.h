// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/ProtoCharacter.h"
#include "ProtoNonPlayer.generated.h"

class UProtoContactableComponent;

UCLASS()
class PROTO_API AProtoNonPlayer : public AProtoCharacter
{
	GENERATED_BODY()

public:
	AProtoNonPlayer();

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Components")
	UProtoContactableComponent* GetContactableComponent() const { return ContactableComponent; }

protected:

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoContactableComponent> ContactableComponent;
};
