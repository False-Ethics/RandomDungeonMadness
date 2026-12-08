/*
 * @review [build] Recommend re-arranging to put YOUR files towards the bottom
 * (exception being that the corresponding header should always come first)
*/
#include "DungeonGenerator.h"
#include "RoomBase.h"
#include "Components/ArrowComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"

ADungeonGenerator::ADungeonGenerator()
{
	/* @review [logic] Prefer SetRootComponent over direct field assignment for this case */
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

void ADungeonGenerator::BeginPlay()
{
	Super::BeginPlay();
	GenerateDungeon();
}

void ADungeonGenerator::GenerateDungeon()
{
	if (StartRoom == nullptr || Rooms.Num() == 0)
	{
		/* @review [log] Should this warn that Start room is NOT YET set? */
		/* @review [log] Missing feedback for when the user has not provided rooms */
		UE_LOG(LogTemp, Warning, TEXT("DungeonGenerator: Star Room Set!~"));
		return;
	}

	TArray<ARoomBase*> PlacedRooms;     
	TArray<USceneComponent*> OpenExits; 

	
	ARoomBase* FirstRoom = GetWorld()->SpawnActor<ARoomBase>(StartRoom, GetActorLocation(), GetActorRotation());
	/* @review [debug] Use an assertion here if FirstRoom should never be null */
	if (FirstRoom == nullptr)
	{
		return;
	}
	PlacedRooms.Add(FirstRoom);
	OpenExits.Append(FirstRoom->GetExits());

	while (PlacedRooms.Num() < MaxRooms && OpenExits.Num() > 0)
	{
		int32 ExitIndex = FMath::RandRange(0, OpenExits.Num() - 1);
		USceneComponent* Exit = OpenExits[ExitIndex];
		OpenExits.RemoveAt(ExitIndex);

		int32 RoomIndex = FMath::RandRange(0, Rooms.Num() - 1);

		if (Rooms[RoomIndex] == nullptr)
		{
			SpawnWall(Exit);
			continue;
		}

		ARoomBase* DefaultRoom = Rooms[RoomIndex]->GetDefaultObject<ARoomBase>();
		FVector ArrowOffset = DefaultRoom->Direction->GetRelativeLocation();
		float ArrowYaw = DefaultRoom->Direction->GetRelativeRotation().Yaw;

		FRotator Rotation = FRotator(0.f, Exit->GetComponentRotation().Yaw - ArrowYaw, 0.f);
		FVector Location = Exit->GetComponentLocation() - Rotation.RotateVector(ArrowOffset);
		Location.Z = GetActorLocation().Z; //fixed the rooms self adjusting height lmao.
		ARoomBase* NewRoom = GetWorld()->SpawnActor<ARoomBase>(Rooms[RoomIndex], Location, Rotation);
		if (NewRoom == nullptr)
		{
			SpawnWall(Exit);
			continue;
		}

		if (IsOverlapping(NewRoom, PlacedRooms))
		{
			NewRoom->Destroy();
			SpawnWall(Exit);
		}
		else
		{
			PlacedRooms.Add(NewRoom);
			OpenExits.Append(NewRoom->GetExits());
		}
	}

	for (USceneComponent* Exit : OpenExits)
	{
		SpawnWall(Exit);
	}
}


bool ADungeonGenerator::IsOverlapping(ARoomBase* NewRoom, TArray<ARoomBase*> PlacedRooms)
{
	
	for (UPrimitiveComponent* NewBox : NewRoom->GetOverlapShapes())
	{
		//shrinking prevents overlap
		FBox NewBoxArea = NewBox->Bounds.GetBox().ExpandBy(FVector(-5.f, -5.f, 0.f));

		for (ARoomBase* Room : PlacedRooms)
		{
			for (UPrimitiveComponent* OldBox : Room->GetOverlapShapes())
			{
				FBox OldBoxArea = OldBox->Bounds.GetBox();

				if (NewBoxArea.Intersect(OldBoxArea))
				{
					return true;
				}
			}
		}
	}
	return false;
}


void ADungeonGenerator::SpawnWall(USceneComponent* Exit)
{
	/* @review [debug] Use assert if Wall should never be null */
	if (Wall == nullptr)
	{
		return;
	}

	FVector Location = Exit->GetComponentLocation();
	FRotator Rotation = FRotator(0.f, Exit->GetComponentRotation().Yaw, 0.f);
	GetWorld()->SpawnActor<AActor>(Wall, Location, Rotation);
}
