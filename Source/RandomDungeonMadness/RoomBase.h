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

	//@review [design] Move components to private: COMPLETED!!!
	UArrowComponent* GetDirection() const { return Direction; }

	TArray<USceneComponent*> GetExits();
	TArray<UPrimitiveComponent*> GetOverlapShapes();

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	UArrowComponent* Direction;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	USceneComponent* ExitsFolder;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	USceneComponent* OverlapFolder;
};
