import java.util.Scanner;

public class Jugador implements Visible {
    private int vida;
    private int energia;
    private Arma[] armas;
    private int P_points;
    
    /*
    Parametro: No tiene
    *
    Tipo de Retorno: No tiene.
    *
    Inicializa los atributos de la clase Jugador, cabe destacar que armas tendra
    tamano 2 donde armas[0] sera el revolver y armas[1] sera la escopeta cuando esta 
    sea comprada por el jugador.
    */
    public Jugador(){
        this.vida=100;
        this.energia=3;
        this.armas=new Arma[2];
        this.armas[0] = new Revolver();
        this.P_points = 0;
    }
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: char.
    *
    Retorna el caracter que representara a la clase Jugador.
    */
    @Override
    public char getRepresentacion(){
        return 'J';
    }
    /*
    Parametro dmg: int. 
    Parametro jugador: Jugador. 
    Parametro scanner: Scanner. 
    *
    Tipo de Retorno: No tiene.
    *
    Simula el ataque de el enemigo hacia el jugador, dandole la opcion de esquivar
    el ataque dependiendo de si este ultimo tiene energia o no, en caso de que 
    se reciba el ataque, se le restaran puntos de vida al jugador igual al dano 
    hecho por el enemigo, que corresponde al parametro dmg.
    */
    public void recibirDano(int dmg, Jugador jugador, Scanner scanner){
        int energia = jugador.getEnergia(), vida=jugador.getVida();
        System.err.println("El enemigo igualmente te devuelve el ataque");
        
        if(energia!=0){
            System.err.println("Tienes energia, quieres esquivarlo? 1-Si 2-No");
            int opc = scanner.nextInt();
        
            if(opc==1){
                energia-=1;
                jugador.setEnergia(energia);
            }
        
            else{
                vida-=dmg;
                jugador.setVida(vida);
            }
        }
        
        else{
            vida-=dmg;
            jugador.setVida(vida);
        }
    }    
    /*
    Parametro enemigo: Enemigo, enemigo al que se va a disparar. 
    Parametro arma: Arma[], armas del jugador. 
    Parametro scanner: Scanner.
    Parametro jugador: Jugador. 
    *
    Tipo de Retorno: No tiene.
    *
    Gestiona el disparo del jugador hacia el enemigo, dando a escoger el lugar
    del cuerpo al que se desea disparar y el arma con la cual se quiere disparar,
    dependiendo de las armas que tenga el jugador.
    Luego de escoger, se realiza el disparo, restandole puntos de vida al enemigo y 
    dando puntos al jugador en caso de darle el disparo.
    */
    public void Disparar(Enemigo enemigo, Scanner scanner, Arma[] armas, Jugador jugador){ //(, int parte, int arma)
        float prob, dano;
        int HayRevolver=0, HayEscopeta=0, Puntos=jugador.getPoints(), vida_enemigo = enemigo.getVida(), vida_inicio=vida_enemigo;
        System.err.println("Vida del enemigo: "+vida_enemigo);
        System.err.println("Indica a que parte disparale");
        System.err.println("1-Cabeza: ("+enemigo.getProb_Cabeza()+") 2-Torso: ("+enemigo.getProb_Torso()+") 3-Piernas: ("+enemigo.getProb_Pierna()+")");
        int parte = scanner.nextInt();
        
        if(parte==1){//cabeza
            prob = enemigo.getProb_Cabeza();
        }
        else if(parte==2){//torso
            prob = enemigo.getProb_Torso();
        }
        else if(parte==3){//piernas
            prob = enemigo.getProb_Pierna();
        }
        else{
            prob = enemigo.getProb_Pierna();
        }

        for(int i = 0; i<armas.length; i++){
            
            if(armas[i] instanceof Revolver){
                HayRevolver=1;
            }
            
            else if(armas[i] instanceof Escopeta){
                HayEscopeta=1;
            }
        }
        
        if(HayRevolver==1 && HayEscopeta==1){
            System.err.println("Arma: 1-Revolver 2-Escopeta");
            int arma = scanner.nextInt();
        
            if(arma==1){
                dano = armas[0].calcularDano(prob);
                vida_enemigo-=dano;
                enemigo.setVida(vida_enemigo);
        
                if((vida_enemigo < vida_inicio) && parte==1 && vida_enemigo>0){
                    Puntos+=10;
                    System.err.println("Danaste al enemigo en la cabeza, recibes 10 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
        
                else if((vida_enemigo < vida_inicio) && parte==2 && vida_enemigo>0){
                    Puntos+=5;
                    System.err.println("Danaste al enemigo en el torso, recibes 5 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
        
                else if((vida_enemigo < vida_inicio) && parte==3 && vida_enemigo>0){
                    Puntos+=8;
                    System.err.println("Danaste al enemigo en una pierna, recibes 8 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
                
                else if(vida_enemigo<=0 && parte==1){
                    Puntos+=30;
                    System.err.println("Mataste al enemigo, recibes 30 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
        
                else if(vida_enemigo<=0 && parte==2){
                    Puntos+=15;
                    System.err.println("Mataste al enemigo, recibes 15 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
        
                else if(vida_enemigo<=0 && parte==3){
                    Puntos+=20;
                    System.err.println("Mataste al enemigo, recibes 20 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
                
            }
        
            else{
                dano =armas[1].calcularDano(prob);
                vida_enemigo-=dano;
                enemigo.setVida(vida_enemigo);
                
                if((vida_enemigo < vida_inicio) && parte==1 && vida_enemigo>0){
                    Puntos+=10;
                    System.err.println("Danaste al enemigo en la cabeza, recibes 10 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
        
                else if((vida_enemigo < vida_inicio) && parte==2 && vida_enemigo>0){
                    Puntos+=5;
                    System.err.println("Danaste al enemigo en el torso, recibes 5 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
        
                else if((vida_enemigo < vida_inicio) && parte==3 && vida_enemigo>0){
                    Puntos+=8;
                    System.err.println("Danaste al enemigo en una pierna, recibes 8 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
                
                else if(vida_enemigo<=0 && parte==1){
                    Puntos+=30;
                    System.err.println("Mataste al enemigo, recibes 30 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
        
                else if(vida_enemigo<=0 && parte==2){
                    Puntos+=15;
                    System.err.println("Mataste al enemigo, recibes 15 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
        
                else if(vida_enemigo<=0 && parte==3){
                    Puntos+=20;
                    System.err.println("Mataste al enemigo, recibes 20 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
            }
        }
        
        else if(HayRevolver==1 && HayEscopeta==0){
            System.err.println("Arma: 1-Revolver");
            int arma = scanner.nextInt();
        
            if(arma==1){
                dano = armas[0].calcularDano(prob);//armas[0] es el revolver
                vida_enemigo-=dano;
                enemigo.setVida(vida_enemigo);

                if((vida_enemigo < vida_inicio) && parte==1 && vida_enemigo>0){
                    Puntos+=10;
                    System.err.println("Danaste al enemigo en la cabeza, recibes 10 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
        
                else if((vida_enemigo < vida_inicio) && parte==2 && vida_enemigo>0){
                    Puntos+=5;
                    System.err.println("Danaste al enemigo en el torso, recibes 5 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
        
                else if((vida_enemigo < vida_inicio) && parte==3 && vida_enemigo>0){
                    Puntos+=8;
                    System.err.println("Danaste al enemigo en una pierna, recibes 8 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
                
                else if(vida_enemigo<=0 && parte==1){
                    Puntos+=30;
                    System.err.println("Mataste al enemigo, recibes 30 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
        
                else if(vida_enemigo<=0 && parte==2){
                    Puntos+=15;
                    System.err.println("Mataste al enemigo, recibes 15 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
        
                else if(vida_enemigo<=0 && parte==3){
                    Puntos+=20;
                    System.err.println("Mataste al enemigo, recibes 20 puntos de estilo!");
                    jugador.setPoints(Puntos);
                }
            }
        }
    }
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: int.
    *
    Retorna la vida del jugador.
    */
    public int getVida(){
        return vida;
    }
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: int.
    *
    Retorna la energia del jugador.
    */
    public int getEnergia(){
        return energia;
    }
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: Arma[].
    *
    Retorna las armas que tiene el jugador.
    */
    public Arma[] getArmas(){
        return armas;
    }
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: int.
    *
    Retorna los puntos del jugador.
    */
    public int getPoints(){
        return P_points;
    }
    /*
    Parametro vida: int. 
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo vida el valor pasado por parametro, la vida minima es 0 y la maxima es 100.
    */
    public void setVida(int vida){
        if(vida>100){
            this.vida=100;
        }
        else if(vida<0){
            this.vida=0;
        }
        else{
            this.vida = vida;
        }
    }
    /*
    Parametro ene: int. 
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo energia el valor pasado por parametro, el valor minimo de energia
    es 0 y el maximo es 3.
    */
    public void setEnergia(int ene){
        if(ene>3){
            energia = 3;
        }
        else if(ene<0){
            energia=0;
        }
        else{    
            energia=ene;
        }
    }
    /*
    Parametro armas: Arma. 
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo armas el valor pasado por parametro.
    */
    public void setArmas(Arma armas[]){
        this.armas = armas;
    }
    /*
    Parametro points: int. 
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo P_points el valor pasado por parametro.
    */
    public void setPoints(int points){
        if(points<0){
            P_points= 0;
        }
        else{
            P_points = points;
        }
        
    }
}