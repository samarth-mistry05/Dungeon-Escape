// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Misc/Optional.h"
#include "Mover1.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class DUNGEONESCAPE_API UMover1 : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UMover1();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction) override;

	UPROPERTY(EditAnywhere)
	FVector MoveOffset;

	UPROPERTY(EditAnywhere)
	float MoveTime = 4.0f;

	FVector StartLocation;
	FVector TargetLocation;

	UPROPERTY(VisibleAnywhere)
	bool ReachedTarget = false;

	bool GetShouldMove();
	void SetShouldMove(bool NewShouldMove);

private:
	UPROPERTY(VisibleAnywhere)
	bool ShouldMove = false;
};
