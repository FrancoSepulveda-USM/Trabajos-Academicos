import java.util.Random;
import java.util.Scanner;

public class Arena {
    private int ronda;
    private int tamano;
    private Visible[] mapa;
    private Jugador jugador;
    private Terminal terminal;
    private int posicion_terminal;
    private int posicion_jugador;

    /*
    Parametro jugador : Jugador, representa al jugador que se movera por el mapa.
    Parametro tamano : int, tamano de la arena.
    Parametro terminal: Terminal, terminal que se ubicara en el centro del mapa.
    *
    Tipo de Retorno: No tiene
    *
    Inicializa los atributos de la clase Arena, creando el mapa, estableciendo al jugador y
    terminal que estaran en el mapa junto con sus posiciones, aparte se encarga de llamar a 
    la funcion nuevaRonda que se encarga crear los enemigos y ponerlos en el mapa.
    */
    public Arena(int tamano, Jugador jugador, Terminal terminal){
        
        this.ronda=0;
        this.tamano=tamano;
        this.mapa = new Visible[tamano];
        this.posicion_terminal=(int)Math.ceil(tamano/2);
        this.jugador=jugador;
        this.terminal=terminal;
        this.mapa[posicion_terminal]=terminal;
        this.mapa[posicion_terminal+1]=jugador;
        this.posicion_jugador = posicion_terminal+1;
        nuevaRonda();
    }
    
    /*
    Parametro: No tiene
    *
    Tipo de Retorno: No tiene
    *
    Muestra el estado del mapa, es decir, muestra el mapa con los enemigos, el jugador y la terminal que 
    hay en el.
    */
    public void mostrar(){
        
        int tamano = getTamano();
        Visible [] mapa = getMapa();
        
        for (int i=0; i<tamano ; i++){
            System.out.print("---");
        }
        
        System.out.println("");
        
        for (int i=0; i<tamano ; i++){
            System.out.print("|");
            
            if(mapa[i] != null){
                System.out.print(" "+mapa[i].getRepresentacion()+" ");
            }
            else{
                System.out.print("  ");
            }
        }
        System.out.print("|");
        System.out.println("");
        
        for (int i=0; i<tamano ; i++){
            System.out.print("---");
        }  
        System.out.println("");
    }

    /*
    Parametro: No tiene
    *
    Tipo de Retorno: No tiene
    *
    Se encarga de crear 3 enemigos y ponerles en ubicaciones aleatorias dentro del mapa, siempre y cuando
    esa ubicacion no este ocupada por el jugador o la terminal. Aparte aumenta en 1 el valor del atributo
    ronda.
    */
    public void nuevaRonda(){
        
        Random rand = new Random();
        int tam_limite = getTamano(), i=0, numeroAleatorio, pos, pos_jugador=getPosicion_Jugador();
        Visible [] mapa = getMapa();
        Jugador Jugador = getJugador();
        setRonda();
        mapa[pos_jugador]=null;
        mapa[posicion_terminal+1]=Jugador;
        //this.posicion_jugador=posicion_terminal+1; 
        setPosicion_Jugador(posicion_terminal+1);
        
        while(i<3){
            numeroAleatorio = rand.nextInt(3) + 1;
        
            switch (numeroAleatorio) {
                case 1:
                    Husk husk = new Husk();
        
                    while (true) {
                        pos = rand.nextInt(tam_limite);
        
                        if(mapa[pos]==null){
                            mapa[pos]=husk;
                            break;
                        }
                    }
                break;
                
                case 2:
                    Tanker tank = new Tanker();
        
                    while (true) {
                        pos = rand.nextInt(tam_limite);
        
                        if(mapa[pos]==null){
                            mapa[pos]=tank;
                            break;
                        }
                    }
                break;
                
                case 3:
                    Runner run = new Runner();
        
                    while (true) {
                        pos = rand.nextInt(tam_limite);
        
                        if(mapa[pos]==null){
                            mapa[pos]=run;
                            break;
                        }
                    }
                break;

                default:
                    break;
            }
            i++;
        }
    }
    
    /*
    Parametro mov : int, Indica hacia donde se movera el jugador(mov=1->derecha, mov=2->izquierda).
    Parametro scanner : Scanner, sirve para hacer input desde la consola
    *
    Tipo de Retorno: No tiene
    *
    Mueve al jugador por el mapa y gestiona las distintos eventos que pueden ocurrir cuando el jugador 
    se mueve a la direccion indicada. Los eventos serian los siguientes: Toparse con la terminal, 
    toparse con un enemigo o que no haya nada. Dependiendo el caso llama a una funcion respectiva.  
    */
    public void mover(int mov, Scanner scanner){
        
        Visible[] mapa = getMapa();
        int posicion = getPosicion_Jugador();
        int tamano = getTamano();
        
        if(mov==1){
            
            if((posicion==tamano-1 && (mapa[0] instanceof Husk || mapa[0] instanceof Tanker || mapa[0] instanceof Runner))){
                System.err.println("Hay un enemigo, acabalo");
            
                if(mapa[0] instanceof Husk){
                    jugador.Disparar((Husk) mapa[0], scanner, jugador.getArmas(), jugador);
                    jugador.recibirDano(((Husk)mapa[0]).getAtaque(), jugador, scanner);
                }

                else if(mapa[0] instanceof Tanker){
                    jugador.Disparar((Tanker) mapa[0], scanner, jugador.getArmas(), jugador);
                    jugador.recibirDano(((Tanker)mapa[0]).getAtaque(), jugador, scanner);
                }

                else if(mapa[0] instanceof Runner){
                    jugador.Disparar((Runner) mapa[0], scanner, jugador.getArmas(), jugador);
                    jugador.recibirDano(((Runner)mapa[0]).getAtaque(), jugador, scanner);
                }
            }
            
            else if(posicion!=tamano-1){
            
                if(mapa[posicion+1] instanceof Husk || mapa[posicion+1] instanceof Tanker || mapa[posicion+1] instanceof Runner){
                    System.err.println("Hay un enemigo, acabalo");
            
                    if(mapa[posicion+1] instanceof Husk){
                        jugador.Disparar((Husk) mapa[posicion+1], scanner, jugador.getArmas(), jugador);
                        jugador.recibirDano(((Husk)mapa[posicion+1]).getAtaque(), jugador, scanner);
                    }
    
                    else if(mapa[posicion+1] instanceof Tanker){
                        jugador.Disparar((Tanker) mapa[posicion+1], scanner, jugador.getArmas(), jugador);
                        jugador.recibirDano(((Tanker)mapa[posicion+1]).getAtaque(), jugador, scanner);
                    }
    
                    else if(mapa[posicion+1] instanceof Runner){
                        jugador.Disparar((Runner) mapa[posicion+1], scanner, jugador.getArmas(), jugador);
                        jugador.recibirDano(((Runner)mapa[posicion+1]).getAtaque(), jugador, scanner);
                    }
                }
            
                else if(mapa[posicion+1] instanceof Terminal){
                    int op;
                    System.err.println("Te encuentras en la terminal.");
                    System.err.println("Opcion 1->Comprar, Opcion 2->Pasar de largo");
                    op = scanner.nextInt();
            
                    if(op==1){
                        System.err.println("Bienvenido a la Tienda! Indica que quieres comprar");
                        System.err.println("1-Vida 2-Energia 3-Arma 4-Volver");
                        int t = scanner.nextInt();
            
                        switch (t) {
                            case 1:
                                terminal.comprarVida(jugador, scanner);
                                break;
                            case 2:
                                terminal.comprarEnergia(jugador, scanner);
                                break;
                            case 3:
                                terminal.comprarArma(jugador, scanner);
                                break;
                            default:
                                break;
                        }
                    }
            
                    else{
            
                        if(mapa[posicion+2] instanceof Husk || mapa[posicion+2] instanceof Tanker || mapa[posicion+2] instanceof Runner){
                            System.err.println("Hay un enemigo al otro lado, acabalo");
                        }
            
                        else{
                            mapa[posicion]=null;
                            mapa[posicion+2]=jugador;
                            Mover_Jugador(1);
                            Mover_Jugador(1);
                        }
                    }
                }
            
                else{
                    mapa[posicion]=null;
                    mapa[posicion+1]=jugador;
                    Mover_Jugador(mov);
                }
            }
            
            else if((posicion==tamano-1) && mapa[0]==null){
                mapa[posicion]=null;
                mapa[0]=jugador;
                Mover_Jugador(2);
            }
            
        }
        
        else{
            
            if((posicion==0 && (mapa[tamano-1] instanceof Husk || mapa[tamano-1] instanceof Tanker || mapa[tamano-1] instanceof Runner))){
                System.err.println("Hay un enemigo, acabalo");
            
                if(mapa[tamano-1] instanceof Husk){
                    jugador.Disparar((Husk) mapa[tamano-1], scanner, jugador.getArmas(), jugador);
                    jugador.recibirDano(((Husk)mapa[tamano-1]).getAtaque(), jugador, scanner);
                }

                else if(mapa[tamano-1] instanceof Tanker){
                    jugador.Disparar((Tanker) mapa[tamano-1], scanner, jugador.getArmas(), jugador);
                    jugador.recibirDano(((Tanker)mapa[tamano-1]).getAtaque(), jugador, scanner);
                }

                else if(mapa[tamano-1] instanceof Runner){
                    jugador.Disparar((Runner) mapa[tamano-1], scanner, jugador.getArmas(), jugador);
                    jugador.recibirDano(((Runner)mapa[tamano-1]).getAtaque(), jugador, scanner);
                }
            }

            else if(posicion != 0){
            
                if((mapa[posicion-1] instanceof Husk || mapa[posicion-1] instanceof Tanker || mapa[posicion-1] instanceof Runner)){
                    System.err.println("Hay un enemigo, acabalo");
            
                    if(mapa[posicion-1] instanceof Husk){
                        jugador.Disparar((Husk) mapa[posicion-1], scanner, jugador.getArmas(), jugador);
                        jugador.recibirDano(((Husk)mapa[posicion-1]).getAtaque(), jugador, scanner);
                    }
    
                    else if(mapa[posicion-1] instanceof Tanker){
                        jugador.Disparar((Tanker) mapa[posicion-1], scanner, jugador.getArmas(), jugador);
                        jugador.recibirDano(((Tanker)mapa[posicion-1]).getAtaque(), jugador, scanner);
                    }
    
                    else if(mapa[posicion-1] instanceof Runner){
                        jugador.Disparar((Runner) mapa[posicion-1], scanner, jugador.getArmas(), jugador);
                        jugador.recibirDano(((Runner)mapa[posicion-1]).getAtaque(), jugador, scanner);
                    }
                }
                else if(mapa[posicion-1] instanceof Terminal){
                    int op;
                    System.err.println("Te encuentras en la terminal.");
                    System.err.println("Opcion 1->Comprar, Opcion 2->Pasar de largo");
                    op = scanner.nextInt();
            
                    if(op==1){
                        System.err.println("Bienvenido a la Tienda! Indica que quieres comprar");
                        System.err.println("1-Vida 2-Energia 3-Arma 4-Volver");
                        int t = scanner.nextInt();
            
                        switch (t) {
                            case 1:
                                terminal.comprarVida(jugador, scanner);
                                break;
                            case 2:
                                terminal.comprarEnergia(jugador, scanner);
                                break;
                            case 3:
                                terminal.comprarArma(jugador, scanner);
                                break;
                            default:
                                break;
                        }
                    }
            
                    else{
            
                        if(mapa[posicion-2] instanceof Husk || mapa[posicion-2] instanceof Tanker || mapa[posicion-2] instanceof Runner){
                            System.err.println("Hay un enemigo al otro lado, acabalo");
            
                            if(mapa[posicion-2] instanceof Husk){
                                jugador.Disparar((Husk) mapa[posicion-2], scanner, jugador.getArmas(), jugador);
                                jugador.recibirDano(((Husk)mapa[posicion-2]).getAtaque(), jugador, scanner);
                            }
            
                            else if(mapa[posicion-2] instanceof Tanker){
                                jugador.Disparar((Tanker) mapa[posicion-2], scanner, jugador.getArmas(), jugador);
                                jugador.recibirDano(((Tanker)mapa[posicion-2]).getAtaque(), jugador, scanner);
                            }
            
                            else if(mapa[posicion-2] instanceof Runner){
                                jugador.Disparar((Runner) mapa[posicion-2], scanner, jugador.getArmas(), jugador);
                                jugador.recibirDano(((Runner)mapa[posicion-2]).getAtaque(), jugador, scanner);
                            }
                        }
            
                        else{
                            mapa[posicion]=null;
                            mapa[posicion-2]=jugador;
                            Mover_Jugador(0);
                            Mover_Jugador(0);
                        }
                    }
                }
            
                else{
                    mapa[posicion]=null;
                    mapa[posicion-1]=jugador;
                    Mover_Jugador(mov);
                }
            }
            
            else if((posicion==0) && mapa[tamano-1]==null){
                mapa[posicion]=null;
                mapa[tamano-1]=jugador;
                Mover_Jugador(3);
            }
            
        }

        eliminarEnemigos();
        if(getCantEnemigos()==0){
            nuevaRonda();
        }
        
    }
    /*
    Parametro: No tiene
    *
    Tipo de Retorno: No tiene
    *
    Elimina del mapa a los enemigos que tengan vida igual o menor a 0.  
    */
    private void eliminarEnemigos(){
        Visible[] mapa = getMapa();
        int tamano = getTamano();
        for (int i=0; i<tamano; i++){
            if(mapa[i] instanceof Husk){
                Husk husk = (Husk) mapa[i];
                if(husk.getVida()<=0){
                    mapa[i]=null;
                }
            }
            else if(mapa[i] instanceof Runner){
                Runner run = (Runner) mapa[i];
                if(run.getVida()<=0){
                    mapa[i]=null;
                }
            }
            else if(mapa[i] instanceof Tanker){
                Tanker tank = (Tanker) mapa[i];
                if(tank.getVida()<=0){
                    mapa[i]=null;
                }
            }
        }
    }
    
    /*
    Parametro: No tiene.
    *
    Tipo de Retorno: int, cantidad de enemigos en el mapa.
    *
    Se utiliza para contar la cantidad de enemigos existentes en el mapa.
    */
    private int getCantEnemigos(){
        Visible [] mapa = getMapa();
        int tamano = getTamano(), cantidad=0;
        
        for (int i=0; i<tamano; i++){
        
            if(mapa[i] instanceof Husk || mapa[i] instanceof Runner || mapa[i] instanceof Tanker){
                cantidad++;
            }
        }
        return cantidad;
    }

    /*
    Parametro: No tiene
    *
    Tipo de Retorno: int, tamano del mapa.
    *
    Retorna el tamano del mapa.
    */
    public int getTamano(){
        return this.tamano;
    }

    /*
    Parametro: No tiene
    *
    Tipo de Retorno: int, ronda actual.
    *
    Retorna el la ronda actual.
    */
    public int getRonda(){
        return this.ronda;
    }

    /*
    Parametro: No tiene
    *
    Tipo de Retorno: Visible[], es el mapa.
    *
    Retorna el mapa.
    */
    public Visible[] getMapa(){
        return this.mapa;
    }

    /*
    Parametro: No tiene
    *
    Tipo de Retorno: int, posicion del jugador.
    *
    Retorna la posicion actual del jugador.
    */
    public int getPosicion_Jugador(){
        return this.posicion_jugador;
    }

    /*
    Parametro: No tiene
    *
    Tipo de Retorno: int, posicion de la terminal.
    *
    Retorna la posicion de la terminal.
    */
    public int getPosicionTer(){
        return this.posicion_terminal;
    }

    /*
    Parametro: No tiene
    *
    Tipo de Retorno: Jugador, jugador que esta en la arena.
    *
    Retorna al jugador.
    */
    public Jugador getJugador(){
        return this.jugador;
    }

    /*
    Parametro: No tiene
    *
    Tipo de Retorno: Terminal, terminal colocada en el mapa.
    *
    Retorna la terminal.
    */
    public Terminal getTerminal(){
        return this.terminal;
    }

    /*
    Parametro x: int.
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo tamano un valor x.
    */
    public void setTamano(int x){
        tamano=x;
    }

    /*
    Parametro: No tiene
    *
    Tipo de Retorno: No tiene.
    *
    Aumenta en 1 el atributo ronda.
    */
    public void setRonda(){
        ronda++;
    }

    /*
    Parametro tamano: int.
    *
    Tipo de Retorno: No tiene.
    *
    Crea el mapa con un tamano.
    */
    public void setMapa(int tamano){
        mapa = new Visible[tamano];
    }

    /*
    Parametro posicion: int.
    *
    Tipo de Retorno: No tiene.
    *
    Le da al atributo posicion_jugador el valor de la posicion pasada por parametro
    */
    public void setPosicion_Jugador(int posicion){
        this.posicion_jugador=posicion;
    }

    /*
    Parametro mov: int.
    *
    Tipo de Retorno: No tiene.
    *
    Mueve al jugador por el mapa, el movimiento depende de la variable pasada por parametro.
    */
    public void Mover_Jugador(int mov){
        if(mov==1){
            this.posicion_jugador++;
        }
        else if(mov==2){
            this.posicion_jugador = 0;
        }
        else if(mov==3){
            this.posicion_jugador = tamano-1;
        }
        else{
            this.posicion_jugador--;
        }
    }

    /*
    Parametro posicion: int.
    *
    Tipo de Retorno: No tiene.
    *
    Establece el atributo posicion_terminal con el valor de la posicion pasada por parametro
    */
    public void setPosicionTer(int posicion){
        this.posicion_terminal=posicion;
    }

    /*
    Parametro jugador: Jugador
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo jugador el jugador pasado por parametro.
    */
    public void setJugador(Jugador Jugador){
        this.jugador=Jugador;
    }

    /*
    Parametro terminal: Terminal. 
    *
    Tipo de Retorno: No tiene.
    *
    Asigna al atributo terminal la terminal pasada por parametro.
    */
    public void setTerminal(Terminal terminal){
        this.terminal = terminal;
    }
}
