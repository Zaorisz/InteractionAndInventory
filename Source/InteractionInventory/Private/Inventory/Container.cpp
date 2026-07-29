#include "Inventory/Container.h"

#include "Inventory/InventoryComponent.h"
#include "Inventory/InventoryItemData.h"
#include "Inventory/PickUp.h"


AContainer::AContainer()
{
	PrimaryActorTick.bCanEverTick = false;
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(GetRootComponent());
	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("Inventory Component"));
}

void AContainer::OnInteract_Implementation(AActor* Interactor)
{
	if (!InventoryComponent->IsInventoryEmpty())
	{
		for (int i = 0; i < InventoryComponent->Inventory.Num(); i++)
		{
			UClass* LoadedClass = InventoryComponent->Inventory[i].InventoryItem->ItemActor.LoadSynchronous();
			FActorSpawnParameters SpawnParams{};
			APickUp* Pickup = GetWorld()->SpawnActor<APickUp>(LoadedClass, GetActorLocation() + FVector(0, 0, 100),
			                                                  GetActorRotation(), SpawnParams);
			Pickup->Quantity = InventoryComponent->Inventory[i].Quantity;
			InventoryComponent->TryRemoveFromInventory(i);
		}
	}
}

void AContainer::GetInteractionText_Implementation()
{
	if (!InventoryComponent->IsInventoryEmpty())
	{
		GEngine->AddOnScreenDebugMessage(1, 1.0f, FColor::Green, "Press LMB to Open Container");
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(1, 1.0f, FColor::Green, "Empty");
	}
}
