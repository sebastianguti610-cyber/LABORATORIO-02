// ============================================================
//  EABarco.h  –  Enemigo Acuático: Barco
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "EnemigoAcuatico.h"
#include "EABarco.generated.h"

UCLASS(Blueprintable)
class NAVESUSFX_012026_API AEABarco : public AEnemigoAcuatico
{
    GENERATED_BODY()

public:
    AEABarco();

    /** Número de cañones */
    UPROPERTY(Category = "Barco", EditAnywhere, BlueprintReadWrite)
    int32 NumCanones = 4;

    /** ¿Tiene cubierta de aterrizaje para helicópteros? */
    UPROPERTY(Category = "Barco", EditAnywhere, BlueprintReadWrite)
    bool bTieneCubiertaHelicoptero = false;

protected:
    virtual void ConfigurarMalla() override;
};