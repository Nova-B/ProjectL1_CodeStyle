// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Components/ControllerComponent.h"
#include "Cosmetics/LCharacterPartTypes.h"

#include "LControllerComponent_CharacterParts.generated.h"

class ULPawnComponent_CharacterParts;

// A character part requested on a controller component
/** 컨트롤러 컴포넌트가 소유하는 Character Parts */
USTRUCT()
struct FLControllerCharacterPartEntry
{
	GENERATED_BODY()

	FLControllerCharacterPartEntry()
	{}

public:
	// The character part being represented
	/** Character Part에 대한 정의(메타 데이터 = 가벼움) */
	UPROPERTY(EditAnywhere, meta = (ShowOnlyInnerProperties))
	FLCharacterPart Part;

	// The handle if already applied to a pawn
	/** Character Part 핸들(고유값) = Controller가 Possess하고 있는 Pawn에서 생성한 인스턴스 Character part의 핸들값 */
	FLCharacterPartHandle Handle;

};

/**
 * 
 */
UCLASS()
class L1_API ULControllerComponent_CharacterParts : public UControllerComponent
{
	GENERATED_BODY()
	
public:
	ULControllerComponent_CharacterParts(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~UActorComponent interface
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~End of UActorComponent interface

	// Adds a character part to the actor that owns this customization component, should be called on the authority only
	//블루프린트 확장성을 위한 함수
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = Cosmetics)
	void AddCharacterPart(const FLCharacterPart& NewPart);

protected:
	UPROPERTY(EditAnywhere, Category = Cosmetics)
	TArray<FLControllerCharacterPartEntry> CharacterParts;

private:
	ULPawnComponent_CharacterParts* GetPawnCustomizer() const;

	UFUNCTION()
	void OnPossessedPawnChanged(APawn* OldPawn, APawn* NewPawn);

	void AddCharacterPartInternal(const FLCharacterPart& NewPart);

	// Removes all added character parts, should be called on the authority only
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = Cosmetics)
	void RemoveAllCharacterParts();

};
