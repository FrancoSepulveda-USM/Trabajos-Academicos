import java.util.Scanner;

public class Ultrajava {
    public static void main(String[] args) {
        Jugador Jugador = new Jugador();
        Terminal terminal = new Terminal();
        Arena Arena = new Arena(15, Jugador, terminal);
        int opcion = 1, accion=0, ronda=0;
        boolean salir=true;
        Arena.mostrar();
        Scanner scanner = new Scanner(System.in);
        
        while(salir){
            if(Arena.getRonda()!=ronda && Arena.getRonda()!=4){
                System.err.println("RONDA "+Arena.getRonda());
                ronda=Arena.getRonda();
            }    
            
            System.out.println("Que quieres hacer!");
            System.out.println("1-Ver estadisticas 2-Mover 3-Terminar Juego");
            accion=scanner.nextInt();
            
            switch (accion) {
                case 1:
                    System.out.println("Vida: "+ Jugador.getVida());
                    System.out.println("Energia: "+Jugador.getEnergia());
                    System.out.println("P_points: "+Jugador.getPoints());
                    break;
                case 2:
                    System.out.println("Hacia donde te quieres dirigir");
                    System.out.println("1: Derecha, 2: Izquierda, 3: Quedarse en el sitio");
                    opcion = scanner.nextInt();
            
                    if(opcion == 1){
                        Arena.mover(1, scanner);
                    }
            
                    else if(opcion == 2){
                        Arena.mover(0, scanner);
                    }
                    break;    
                case 3:
                    salir=false;
                    break;
                default:
                    break;
            }
            
            if(Jugador.getVida()<=0){
                System.err.println("Oh no! Has muerto, se acabo el juego");
                salir=false;
            }
            if(Arena.getRonda()==4){
                System.err.println("Felicidades, Ganaste!");
                break;
            }
            Arena.mostrar();
            System.err.println();
        }
        scanner.close();
    } 
}
