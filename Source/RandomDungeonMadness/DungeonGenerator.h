#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DungeonGenerator.generated.h"

class ARoomBase;

UCLASS()
class RANDOMDUNGEONMADNESS_API ADungeonGenerator : public AActor
{
	GENERATED_BODY()

public:
	ADungeonGenerator();

	UPROPERTY(EditAnywhere, Category = "Dungeon")
	TSubclassOf<ARoomBase> StartRoom;
	
	UPROPERTY(EditAnywhere, Category = "Dungeon")
	TSubclassOf<ARoomBase> EndRoom;

	UPROPERTY(EditAnywhere, Category = "Dungeon")
	TArray<TSubclassOf<ARoomBase>> Rooms;

	UPROPERTY(EditAnywhere, Category = "Dungeon")
	TSubclassOf<AActor> Wall;

	UPROPERTY(EditAnywhere, Category = "Dungeon")
	int32 MaxRooms = 10;

protected:
	virtual void BeginPlay() override;

private:
	void GenerateDungeon();
	bool IsOverlapping(ARoomBase* NewRoom, TArray<ARoomBase*> PlacedRooms);
	void SpawnWall(USceneComponent* Exit);
};
