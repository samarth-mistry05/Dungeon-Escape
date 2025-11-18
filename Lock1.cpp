// Fill out your copyright notice in the Description page of Project Settings.

#include "Lock1.h"

// Sets default values
ALock1::ALock1()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("Root Comp"));
	SetRootComponent(RootComp);

	TriggerComp = CreateDefaultSubobject<UTriggerComponent>(TEXT("Trigger Comp"));
	TriggerComp->SetupAttachment(RootComp);

	KeyItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh Comp"));
	KeyItemMesh->SetupAttachment(RootComp);

	Tags.Add("Lock");
}

// Called when the game starts or when spawned
void ALock1::BeginPlay()
{
	Super::BeginPlay();
	 
	SetIsKeyPlaced(false);
}

// Called every frame
void ALock1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	

}

void ALock1::SetIsKeyPlaced(bool NewIsKeyPlaced)
{
	IsKeyPlaced = NewIsKeyPlaced;
	TriggerComp->Trigger(NewIsKeyPlaced);
	KeyItemMesh->SetVisibility(NewIsKeyPlaced);
	 UE_LOG(LogTemp, Warning, TEXT("KeyItemMesh visibility set to TRUE"));
}


bool ALock1::GetIsKeyPlaced()
{
	return IsKeyPlaced;
}
