public abstract class Enemigo implements Visible{
    private int vida;
    private int atk;
    private float prob_torso;
    private float prob_pierna;
    private float prob_cabeza;

    /*
    Parametro vida: int. 
    Parametro ata: int. 
    Parametro torso: float. 
    Parametro pierna: float. 
    Parametro cabeza: float. 
    *
    Tipo de Retorno: No tiene.
    *
    Inicializa los atributos de la clase con los valores pasados por parametro.
    */
    public Enemigo(int vida, int ata, float torso, float pierna, float cabeza){
        this.vida = vida;
        this.atk = ata;
        this.prob_torso = torso;
        this.prob_pierna = pierna;
        this.prob_cabeza = cabeza;
    }

    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: int.
    *
    Retorna el valor del atributo vida.
    */
    public int getVida(){
        return this.vida;
    }
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: int.
    *
    Retorna el valor del atributo atk.
    */
    public int getAtaque(){
        return this.atk;
    }
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: float.
    *
    Retorna el valor del atributo prob_torso.
    */
    public float getProb_Torso(){
        return this.prob_torso;
    }
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: float.
    *
    Retorna el valor del atributo prob_pierna.
    */
    public float getProb_Pierna(){
        return this.prob_pierna;
    }
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: float.
    *
    Retorna el valor del atributo prob_cabeza.
    */
    public float getProb_Cabeza(){
        return this.prob_cabeza;
    }

    /*
    Parametro v: int. 
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo vida el valor pasado por parametro.
    */
    public void setVida(int v){
        vida = v;
    }
    /*
    Parametro ata: int. 
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo atk el valor pasado por parametro.
    */
    public void setAtaque(int ata){
        atk = ata;
    }
    /*
    Parametro torso: float. 
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo prob_torso el valor pasado por parametro.
    */
    public void setProb_Torso(float torso){
        prob_torso=torso;
    }
    /*
    Parametro pierna: float. 
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo prob_pierna el valor pasado por parametro.
    */
    public void setProb_Pierna(float pierna){
        prob_pierna=pierna;
    }
    /*
    Parametro cabeza: float. 
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo prob_cabeza el valor pasado por parametro.
    */
    public void setProb_Cabeza(float cabeza){
        prob_cabeza=cabeza;
    }
}
