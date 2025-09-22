// Fill out your copyright notice in the Description page of Project Settings.


#include "MyCollectable.h"
#include "MessageEndpointBuilder.h"
#include "MyGameModeBase.h"

FMyCollectable::FMyCollectable(FColor Color, AMyGameModeBase* OwnerActor)
{
	GameMode_Ref = OwnerActor;

	//IMessageBus sender init
	SenderEndpoint = FMessageEndpoint::Builder("Sender_FSimpleCollectable_Runnable").Build();
}

FMyCollectable::~FMyCollectable()
{
}

uint32 FMyCollectable::Run()
{
	uint32 i = 0;
	while (!bIsStopCollectable)
	{
		FPlatformProcess::Sleep(2.0f);
		
		FInfoNPC newNPC;
		newNPC.Id = i;
		i++;
		
		

		{
			GameMode_Ref->FirstNameMutex.Lock();
			int32 SizeNames = GameMode_Ref->FirstNames.Num();
			int32 RandNameIndex = FMath::RandHelper(SizeNames - 1);
			newNPC.Name = GameMode_Ref->FirstNames[RandNameIndex];
			GameMode_Ref->FirstNames.RemoveAt(RandNameIndex);
			GameMode_Ref->FirstNameMutex.Unlock();
		}

		TArray<FString> AviableSecondNames = GameMode_Ref->GetSecondNames();
		int32 SizeSecondNames = AviableSecondNames.Num();

		FString SecondName;
		if (SizeSecondNames > 0)
		{
			GameMode_Ref->SecondNameMutex.Lock();
			int32 RandNameIndex = FMath::RandHelper(SizeSecondNames-1);
			newNPC.SecondName = GameMode_Ref->CurrentSecondName[RandNameIndex];
			GameMode_Ref->CurrentSecondName.Remove(newNPC.SecondName);	
			GameMode_Ref->SecondNameMutex.Unlock();
		}

		{
			FScopeLock NpcScopedLock(&GameMode_Ref->NPCInfoMutex);
			GameMode_Ref->NPCInfo.Add(newNPC);	
		}
		
		newNPC.ColorNPC = newNPC.ColorNPC.MakeRandomColor();
		newNPC.Age = FMath::RandHelper(98) + 1;
		
		//IMessageBus send
		if(SenderEndpoint.IsValid())
			SenderEndpoint->Publish<FInfoNPC>(new FInfoNPC(newNPC));
		
		//how spawn? check AThreadExampleGameModeBase::EventMessageNPC
		//myCuteCube = Cast<ADumbCuteCube>(myWorld->SpawnActor(GameMode_Ref->SpawnObjectThread); //we can't create AActor object UObject in Separate Thread only in InGameThread, not recommender and not safe
	}
	return 0;
}

void FMyCollectable::Stop()
{
	bIsStopCollectable = true;	
}

void FMyCollectable::Exit()
{
	if(SenderEndpoint.IsValid())
		SenderEndpoint.Reset();
	
	GameMode_Ref = nullptr;
}



