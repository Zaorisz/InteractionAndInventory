#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/InteractionInterface.h"
#include "Container.generated.h"

class UInventoryComponent;
UCLASS()
class INTERACTIONINVENTORY_API AContainer : public AActor, public IInteractionInterface
{
	GENERATED_BODY()

public:
	AContainer();

	//Interaction Interface
	virtual void OnInteract_Implementation(AActor* Interactor) override;
	virtual void GetInteractionText_Implementation() override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMeshComponent> Mesh = {};
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInventoryComponent> InventoryComponent;
};
