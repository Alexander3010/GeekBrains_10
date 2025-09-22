// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MessageEndpoint.h"

class AMyGameModeBase;
/**
 * 
 */
class THREADGB_API FMyMutex : public FRunnable
{
public:
	FMyMutex(FColor Color, AMyGameModeBase* OwnerActor, bool bIsSecondMode);
	virtual ~FMyMutex() override;

	FColor ThreadColor;
	AMyGameModeBase* GameMode_Ref = nullptr;
	bool bIsGenerateSecondName = false;
	FThreadSafeBool bIsStopNameGenerator = false;
	
	virtual uint32 Run() override;
	virtual void Stop() override;
	virtual void Exit() override;

	//random generators
	int8 GetRandom(int8 min, int8 max);
	bool GetRandom();

	//IMessageBus Setting
	TSharedPtr<FMessageEndpoint, ESPMode::ThreadSafe> SenderEndpoint;
};
