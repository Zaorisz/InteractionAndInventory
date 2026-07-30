#include "Inventory/PickUp.h"

#include "Inventory/InventoryComponent.h"
#include "inventory/InventoryItemData.h"

APickUp::APickUp()
{
	PrimaryActorTick.bCanEverTick = false;
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
	Mesh->SetSimulatePhysics(true);
}

void APickUp::OnInteract_Implementation(AActor* Interactor)
{
	UInventoryComponent* Inventory = Interactor->FindComponentByClass<UInventoryComponent>();
	if (IsValid(Inventory))
	{
		Quantity = Inventory->TryAddToInventory(ItemDescription, Quantity);
		if (Quantity == 0)
		{
			Destroy();
		}
	}
}

void APickUp::GetInteractionText_Implementation()
{
	GEngine->AddOnScreenDebugMessage(1, 1.0f, FColor::Green, "Press LMB to PickUp");
}

void APickUp::BeginPlay()
{
	Super::BeginPlay();
	Mesh->SetStaticMesh(ItemDescription->Mesh.LoadSynchronous());
}
