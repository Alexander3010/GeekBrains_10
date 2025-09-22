// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "MyGameModeBase.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyCube.generated.h"

UCLASS()
class THREADGB_API AMyCube : public AActor
{
	GENERATED_BODY()
	
	public:	
    // Sets default values for this actor's properties
    AMyCube();
    
    protected:
    // Called when the game starts or when spawned
    virtual void BeginPlay() override;
    
    public:	
    // Called every frame
    virtual void Tick(float DeltaTime) override;
    
    void Init(FInfoNPC InitInfo);
        
    UFUNCTION(BlueprintNativeEvent)
    void InitBP(FInfoNPC InitInfo);

};