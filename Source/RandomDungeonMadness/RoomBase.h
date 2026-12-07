#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RoomBase.generated.h"

class UArrowComponent;
class UPrimitiveComponent;




UCLASS()
class RANDOMDUNGEONMADNESS_API ARoomBase : public AActor
{
	GENERATED_BODY()

public:
	ARoomBase();

	/* @review [design] Move components to private
	 * 
	 * Actors components should not be assigned to from outside of this class if
	 * owned and initialized by this actor
	 */

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UArrowComponent* Direction;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USceneComponent* ExitsFolder;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USceneComponent* OverlapFolder;

	TArray<USceneComponent*> GetExits();

	TArray<UPrimitiveComponent*> GetOverlapShapes();
};
