import java.util.Random;

public class Escopeta extends Arma {
    private int perdigones;

    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: No tiene.
    *
    Inicializa los atributos de la clase escopeta(eso incluye los atributos de la
    clase Arma).
    */
    public Escopeta(){
        super(55, 0.5f);
        this.perdigones=5;
    }

    /*
    Parametro prob_hit: float, probabilidad de darle al enemigo. 
    *
    Tipo de Retorno: int.
    *
    Calcula el dano que hara el disparo de la escopeta en base a la probabilidad
    de darle al enemigo(prob_hit).
    */
    public int calcularDano(float prob_hit) {
        float precision = super.getPrecision();
        float total = precision * prob_hit;
        int Aciertos=0, dano = super.getDano();
        Random random = new Random();
        
        for(int i=0; i<5; i++){
            float r = (float) random.nextDouble();
        
            if(r < total){
                Aciertos+=1;
            }
        }
        
        if(Aciertos==0){
            return 0;
        }
        
        else{
            return dano*Aciertos;
        }
    }
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: No tiene.
    *
    Retorna el valor del atributo perdigones.
    */
    public int getPerdigones(){
        return this.perdigones;
    }
    /*
    Parametro cant: int. 
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo perdigones el valor pasado por parametro.
    */
    public void setPerdigones(int cant){
        perdigones = cant;
    }
}
