import java.util.Scanner;

public class Terminal implements Visible{
    private Arma[] armas_disponibles;
    
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: No tiene.
    *
    Inicializa armas_disponibles de tamano 1 ya que solo hay 1 arma disponible para 
    comprar y le asigna la clase escopeta a la casilla.
    */
    public Terminal(){
        this.armas_disponibles = new Arma[1];
        this.armas_disponibles[0]=new Escopeta();
    }
    /*
    Parametro jugador: Jugador.
    Parametro scanner: Scanner. 
    *
    Tipo de Retorno: No tiene.
    *
    Se encarga de gestionar la interaccion de la compra de armas entre el jugador
    y la terminal. Si el jugador tiene la cantidad suficiente de puntos, podra comprar
    la escopeta, en caso contrario, el jugador no puede comprar la escopeta.
    */
    public void comprarArma(Jugador jugador, Scanner scanner){
        Arma[] armas = jugador.getArmas();
        Arma[] armas_disp = getArmasDisponibles();
        int largo = armas.length, flag=0, puntos=jugador.getPoints();
        System.err.println("Puntos disponibles: "+jugador.getPoints());
        System.err.println("Compra un arma");
        System.err.println("1- 60 P_points = Escopeta de 5 Perdigones");
        System.err.println("2- Volver");
        int opcion = scanner.nextInt();
        
        if(opcion == 1 && puntos>=60){
            
            for (int i=0; i<largo; i++){
            
                if(armas[i] instanceof Escopeta){
                    flag = 1;
                }
            }
            
            if (flag==0){
                armas[1] = armas_disp[0];
                puntos-=60;
                jugador.setPoints(puntos);
            }
            
            else{
                System.err.println("Ya posee esta arma");
            }
        }
        
        else if(opcion==2){
            System.err.print("");
        }
        
        else{
            System.err.println("Puntos insuficientes");
        }

    }
    /*
    Parametro jugador: Jugador.
    Parametro scanner: Scanner. 
    *
    Tipo de Retorno: No tiene.
    *
    Se encarga de gestionar la interaccion de la compra de vida entre el jugador
    y la terminal. Si el jugador tiene la cantidad suficiente de puntos, podra comprar
    una cantidad de vida escogida por el jugador, en caso contrario, 
    el jugador no puede comprar.
    */
    public void comprarVida(Jugador jugador, Scanner scanner){
        int vida = jugador.getVida(), puntos=jugador.getPoints();
        System.err.println("Puntos disponibles: "+jugador.getPoints());
        System.err.println("Cuanta vida quieres comprar?");
        System.err.println("1.- 50 P_points = 50 de vida");
        System.err.println("2.- 20 P_points = 25 de vida");
        System.err.println("3- Volver");
        int opcion = scanner.nextInt();
        
        if(opcion == 1 && puntos>=50){
            vida+=50;
            puntos-=50;
            jugador.setVida(vida);
            jugador.setPoints(puntos);
        }
        
        else if (opcion == 2 && puntos>=20){
            vida+=25;
            puntos-=20;
            jugador.setVida(vida);
            jugador.setPoints(puntos);
        }
        
        else if(opcion==3){
            System.err.print("");
        }
        
        else{
            System.err.println("Puntos insuficientes");
        }
    }
    /*
    Parametro jugador: Jugador.
    Parametro scanner: Scanner. 
    *
    Tipo de Retorno: No tiene.
    *
    Se encarga de gestionar la interaccion de la compra de energia entre el jugador
    y la terminal. Si el jugador tiene la cantidad suficiente de puntos, podra comprar
    una cantidad de energia escogida por el jugador, en caso contrario, 
    el jugador no puede comprar.
    */
    public void comprarEnergia(Jugador jugador, Scanner scanner){
        
        int energia = jugador.getEnergia(), puntos=jugador.getPoints();
        System.err.println("Puntos disponibles: "+jugador.getPoints());
        System.err.println("Cuanta vida quieres comprar?");
        System.err.println("1.- 50 P_points = 3 de energia");
        System.err.println("2.- 15 P_points = 1 de energia");
        System.err.println("3.- Volver");
        int opcion = scanner.nextInt();
        if(opcion == 1 && puntos >= 50){
            puntos-=50;
            energia+=3;
            jugador.setEnergia(energia);
            jugador.setPoints(puntos);
        }
        else if (opcion == 2 && puntos>=15){
            puntos-=15;
            energia+=1;
            jugador.setEnergia(energia);
            jugador.setPoints(puntos);
            
        }
        else if(opcion == 3){
            System.err.print("");
        }
        else{
            System.err.println("Puntos insuficientes");
        }
    }
    /*
    Parametro: No tiene. 
    *
    Tipo de Retorno: char.
    *
    Retorna el caracter que representara a la clase Terminal.
    */
    @Override
    public char getRepresentacion(){
        return 'T';
    }
    /*
    Parametro armas: int.
    *
    Tipo de Retorno: No tiene.
    *
    Le da al atributo armas_disponibles el valor de armas.
    */
    public void setArmasDisponibles(Arma[] armas){
        this.armas_disponibles = armas;
    }
    /*
    Parametro: No tiene.
    *
    Tipo de Retorno: Arma[].
    *
    Entrega las armas disponibles de la terminal.
    */
    public Arma[] getArmasDisponibles(){
        return this.armas_disponibles;
    }
}
