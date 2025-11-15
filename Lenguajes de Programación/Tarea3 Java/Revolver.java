import java.util.Random;

public class Revolver extends Arma {
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: No tiene.
    *
    Inicializa los atributos de la clase Revolver (que solo son los atributos de la
    clase Arma).
    */
    public Revolver(){
        super(70, 0.9f);
    }

    /*
    Parametro prob_hit: float, probabilidad de darle al enemigo. 
    *
    Tipo de Retorno: int.
    *
    Calcula el dano que hara el disparo del revolver en base a la probabilidad
    de darle al enemigo(prob_hit).
    */
    public int calcularDano(float prob_hit){
        float precision = super.getPrecision();
        float total = precision * prob_hit;
        int dano = super.getDano();
        Random random = new Random();
        float r = (float) random.nextDouble();
        
        if(r < total){
            return dano;
        }
        else{
            return 0;
        }
    }
}
