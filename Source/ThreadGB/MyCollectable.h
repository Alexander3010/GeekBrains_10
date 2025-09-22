// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "MessageEndpoint.h"

class AMyGameModeBase;
/**
 * 
 */
class THREADGB_API FMyCollectable : public FRunnable
{
public:
	
	FMyCollectable(FColor Color, AMyGameModeBase* OwnerActor);
	virtual ~FMyCollectable() override;

	//setting
	AMyGameModeBase* GameMode_Ref = nullptr;
	FThreadSafeBool bIsStopCollectable = false;
	
	virtual uint32 Run() override;
	virtual void Stop() override;
	virtual void Exit() override;

	//IMessageBus Setting
	TSharedPtr<FMessageEndpoint, ESPMode::ThreadSafe> SenderEndpoint;

};
