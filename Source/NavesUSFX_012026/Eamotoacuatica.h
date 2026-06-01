// ============================================================
//  EAMotoAcuatica.h  –  Enemigo Acuático: Moto Acuática
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "EnemigoAcuatico.h"
#include "EAMotoAcuatica.generated.h"

UCLASS(Blueprintable)
class NAVESUSFX_012026_API AEAMotoAcuatica : public AEnemigoAcuatico
{
    GENERATED_BODY()

public:
    AEAMotoAcuatica();

    /** Número de tripulantes (1 o 2 en moto real) */
    UPROPERTY(Category = "MotoAcuatica", EditAnywhere, BlueprintReadWrite,
        meta = (ClampMin = "1", ClampMax = "2"))
    int32 NumOcupantes = 1;

    /** ¿Porta explosivos? */
    UPROPERTY(Category = "MotoAcuatica", EditAnywhere, BlueprintReadWrite)
    bool bPortaExplosivos = false;

protected:
    virtual void ConfigurarMalla() override;
};