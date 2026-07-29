#pragma once

#include "CoreMinimal.h"
#include "InteractionInterface.h"
#include "GameFramework/Actor.h"
#include "LightSwitch.generated.h"

class ASpotLight;

UCLASS()
class INTERACTIONINVENTORY_API ALightSwitch : public AActor, public IInteractionInterface
{
	GENERATED_BODY()

public:
	ALightSwitch();
	//Interaction Interface
	virtual void OnInteract_Implementation(AActor* Interactor) override;
	virtual void GetInteractionText_Implementation() override;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	TObjectPtr<ASpotLight> Light = {};

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMeshComponent> Mesh = {};
};
