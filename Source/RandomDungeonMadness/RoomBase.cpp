#include "RoomBase.h"
#include "Components/ArrowComponent.h"
#include "Components/PrimitiveComponent.h"

ARoomBase::ARoomBase()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Direction = CreateDefaultSubobject<UArrowComponent>(TEXT("Direction"));
	Direction->SetupAttachment(Root);
	Direction->ArrowColor = FColor::Red;

	ExitsFolder = CreateDefaultSubobject<USceneComponent>(TEXT("ExitsFolder"));
	ExitsFolder->SetupAttachment(Root);

	OverlapFolder = CreateDefaultSubobject<USceneComponent>(TEXT("OverlapFolder"));
	OverlapFolder->SetupAttachment(Root);
}

TArray<USceneComponent*> ARoomBase::GetExits()
{

	TArray<USceneComponent*> Exits;
	ExitsFolder->GetChildrenComponents(false, Exits);
	return Exits;
}

TArray<UPrimitiveComponent*> ARoomBase::GetOverlapShapes()
{

	TArray<USceneComponent*> ChildComponents;
	OverlapFolder->GetChildrenComponents(false, ChildComponents);


	TArray<UPrimitiveComponent*> Shapes;
	for (USceneComponent* Child : ChildComponents)
	{
		UPrimitiveComponent* Shape = Cast<UPrimitiveComponent>(Child);
		if (Shape != nullptr)
		{
			Shapes.Add(Shape);
		}
	}
	return Shapes;
}
