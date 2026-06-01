// ============================================================
//  ETSoldado.h  –  Enemigo Terrestre: Soldado
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "EnemigoTerrestre.h"
#include "ETSoldado.generated.h"

UCLASS(Blueprintable)
class NAVESUSFX_012026_API AETSoldado : public AEnemigoTerrestre
{
    GENERATED_BODY()

public:
    AETSoldado();

    /** Tipo de arma que porta (descriptivo) */
    UPROPERTY(Category = "Soldado", EditAnywhere, BlueprintReadWrite)
    FString TipoArma = TEXT("Rifle");

    /** ¿Puede correr? */
    UPROPERTY(Category = "Soldado", EditAnywhere, BlueprintReadWrite)
    bool bPuedeCorrrer = true;

protected:
    virtual void ConfigurarMalla() override;
};