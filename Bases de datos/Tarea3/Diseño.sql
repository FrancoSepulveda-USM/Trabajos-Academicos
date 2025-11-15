create database tarea3;
use tarea3;

create table Asignatura (
	Id_Asi int auto_increment primary key,
    Nombre_A varchar(45) not null,
    Creditos int(2) not null,
    cantidad_estudiantes int(3) null
);

create table Universidad (
	Id_Universidad int auto_increment primary key,
    Nombre varchar(45) not null,
    Ciudad varchar(45) not null,
    Pais varchar(45)
);

create table Extranjero (
	Id_Est int auto_increment primary key,
    Nombre varchar(45) not null,
    Direccion varchar(45) not null,
    Periodo date not null,
    Pais varchar(45) not null,
    Carrera varchar(45) not null,
    Idioma varchar(45),
    Id_Universidad int not null,
    foreign key (Id_Universidad) references Universidad(Id_Universidad)
);

create table Extranjero_Asignatura (
	Id int auto_increment primary key,
	Id_Est int not null,
    Id_Asi int null,
    unique key (Id_Est, Id_Asi),
    foreign key (Id_Est) references Extranjero(Id_Est),
    foreign key (Id_Asi) references Asignatura(Id_Asi)
);

create table Chileno_CartaVideo (
	Id_Est int auto_increment primary key,
    Nombre varchar(45) not null,
    Direccion varchar(45) not null,
    Periodo date not null,
    Prioridad int(4) not null,
    PuntajePSU int(4) not null,
    PromNotas int(3) not null,
    FechaSol date not null,
	Plazo_Ideal int(3) not null,
    Lugar_Retiro varchar(45) not null
);

CREATE TABLE Universidad_Chileno_CartaVideo (
    Id int auto_increment primary key,
    Id_Est int not null,
    Id_Universidad int null,
    unique key (Id_Est, Id_Universidad),
    foreign key (Id_Est) references Chileno_CartaVideo(Id_Est),
    foreign key (Id_Universidad) references Universidad(Id_Universidad)
);

DELIMITER  //
CREATE TRIGGER aumentar_cantidad
AFTER INSERT ON Extranjero_Asignatura
FOR EACH ROW
BEGIN
    UPDATE Asignatura
    SET cantidad_estudiantes = cantidad_estudiantes + 1
    WHERE Id_Asi = NEW.Id_Asi;
END //


-- Poblar la BD
START TRANSACTION;
INSERT INTO Universidad (Nombre, Ciudad, Pais) 
VALUES 
('Universidad Nacional Autónoma de México', 'Ciudad de México', 'México'),('Harvard University', 'Cambridge', 'Estados Unidos'),('Universidad de Buenos Aires', 'Buenos Aires', 'Argentina'),
('Universidad de Tokio', 'Tokio', 'Japón'),('Universidad de São Paulo', 'São Paulo', 'Brasil');

INSERT INTO Extranjero (Nombre, Direccion, Periodo, Pais, Carrera, Idioma, Id_Universidad) VALUES
('John Doe', '123 Main St', '2024-09-01', 'Estados Unidos', 'Ingeniería', 'Inglés', 1),('Maria Gomez', '456 Elm St', '2024-09-01', 'Argentina', 'Derecho', 'Español', 2),('Hiroshi Tanaka', '789 Pine St', '2024-09-01', 'Japón', 'Medicina', 'Japonés', 3),
('Ana Silva', '101 Maple St', '2024-09-01', 'Brasil', 'Economía', 'Portugués', 4),('Alice Smith', '202 Oak St', '2024-09-01', 'Reino Unido', 'Literatura', 'Inglés', 5),('Carlos Ruiz', '303 Birch St', '2024-09-01', 'México', 'Arquitectura', 'Español', 1),
('Laura Fernandez', '404 Cedar St', '2024-09-01', 'España', 'Biología', 'Español', 2),('Yuki Yamamoto', '505 Spruce St', '2024-09-01', 'Japón', 'Física', 'Japonés', 3),('Pedro Alvarez', '606 Walnut St', '2024-09-01', 'Colombia', 'Química', 'Español', 4),
('Emma Wilson', '707 Ash St', '2024-09-01', 'Canadá', 'Matemáticas', 'Inglés', 5),('Lucia Navarro', '808 Poplar St', '2024-09-01', 'Chile', 'Ingeniería', 'Español', 1),('Miguel Santos', '909 Fir St', '2024-09-01', 'Perú', 'Derecho', 'Español', 2),
('Aiko Nakamura', '1010 Redwood St', '2024-09-01', 'Japón', 'Medicina', 'Japonés', 3),('João Souza', '1111 Palm St', '2024-09-01', 'Brasil', 'Economía', 'Portugués', 4),('Sophia Brown', '1212 Cypress St', '2024-09-01', 'Australia', 'Literatura', 'Inglés', 5),
('Ricardo Diaz', '1313 Willow St', '2024-09-01', 'México', 'Arquitectura', 'Español', 1),('Elena Martinez', '1414 Hickory St', '2024-09-01', 'España', 'Biología', 'Español', 2),('Satoshi Mori', '1515 Sequoia St', '2024-09-01', 'Japón', 'Física', 'Japonés', 3),
('Diego Ramirez', '1616 Pine St', '2024-09-01', 'Colombia', 'Química', 'Español', 4),('Liam Harris', '1717 Oak St', '2024-09-01', 'Reino Unido', 'Matemáticas', 'Inglés', 5),('Valentina Ortiz', '1818 Elm St', '2024-09-01', 'Chile', 'Ingeniería', 'Español', 1),
('Mateo Herrera', '1919 Maple St', '2024-09-01', 'Perú', 'Derecho', 'Español', 2),('Keiko Suzuki', '2020 Birch St', '2024-09-01', 'Japón', 'Medicina', 'Japonés', 3),('Fernanda Costa', '2121 Cedar St', '2024-09-01', 'Brasil', 'Economía', 'Portugués', 4),
('Olivia Johnson', '2222 Spruce St', '2024-09-01', 'Australia', 'Literatura', 'Inglés', 5),('Juan Lopez', '2323 Maple St', '2024-09-01', 'México', 'Ciencias Políticas', 'Español', 1),('Mia Thompson', '2424 Elm St', '2024-09-01', 'Estados Unidos', 'Ingeniería', 'Inglés', 2),
('Chen Wei', '2525 Oak St', '2024-09-01', 'China', 'Filosofía', 'Chino', 3),('Santiago Vega', '2626 Birch St', '2024-09-01', 'Chile', 'Biología', 'Español', 4),('Jorge Perez', '2727 Pine St', '2024-09-01', 'Argentina', 'Historia', 'Español', 5),
('Eve Martinez', '2828 Cedar St', '2024-09-01', 'España', 'Ciencias de la Computación', 'Español', 1),('Oscar Gomez', '2929 Spruce St', '2024-09-01', 'Colombia', 'Sociología', 'Español', 2),('Linda Parker', '3030 Redwood St', '2024-09-01', 'Reino Unido', 'Ingeniería', 'Inglés', 3),
('Hana Kim', '3131 Palm St', '2024-09-01', 'Corea del Sur', 'Química', 'Coreano', 4),('Eduardo Morales', '3232 Cypress St', '2024-09-01', 'México', 'Literatura', 'Español', 5),('Camila Rivera', '3333 Willow St', '2024-09-01', 'Perú', 'Matemáticas', 'Español', 1),
('Pablo Gutierrez', '3434 Hickory St', '2024-09-01', 'Argentina', 'Ingeniería', 'Español', 2),('Ayumi Yamada', '3535 Sequoia St', '2024-09-01', 'Japón', 'Ciencias de la Computación', 'Japonés', 3),('Vitoria Lima', '3636 Pine St', '2024-09-01', 'Brasil', 'Derecho', 'Portugués', 4),
('Dylan Moore', '3737 Oak St', '2024-09-01', 'Canadá', 'Historia', 'Inglés', 5),('Sebastian Rojas', '3838 Elm St', '2024-09-01', 'Colombia', 'Economía', 'Español', 1),('Elisa Hernandez', '3939 Maple St', '2024-09-01', 'México', 'Medicina', 'Español', 2),
('Nina Fischer', '4040 Birch St', '2024-09-01', 'Alemania', 'Derecho', 'Alemán', 3),('Roberto Reyes', '4141 Cedar St', '2024-09-01', 'Chile', 'Física', 'Español', 4),('Ethan Clark', '4242 Spruce St', '2024-09-01', 'Estados Unidos', 'Ciencias Políticas', 'Inglés', 5),
('Luisa Gonzalez', '4343 Pine St', '2024-09-01', 'España', 'Filosofía', 'Español', 1),('Ivan Petrov', '4444 Oak St', '2024-09-01', 'Rusia', 'Química', 'Ruso', 2),('Yasmin Borges', '4545 Elm St', '2024-09-01', 'Brasil', 'Ingeniería', 'Portugués', 3),('Andres Fernandez', '4646 Maple St', '2024-09-01', 'Argentina', 'Economía', 'Español', 4),
('Hannah Lee', '4747 Birch St', '2024-09-01', 'Corea del Sur', 'Medicina', 'Coreano', 5),('Gabriel Morales', '4848 Cedar St', '2024-09-01', 'México', 'Matemáticas', 'Español', 1),
('Victoria Ponce', '4949 Spruce St', '2024-09-01', 'España', 'Ciencias de la Computación', 'Español', 2),('Simon Cooper', '5050 Redwood St', '2024-09-01', 'Reino Unido', 'Ingeniería', 'Inglés', 3),('Martina Rossi', '5151 Palm St', '2024-09-01', 'Italia', 'Derecho', 'Italiano', 4),('Alejandro Alvarez', '5252 Cypress St', '2024-09-01', 'Colombia', 'Química', 'Español', 5),
('Daniela Diaz', '5353 Willow St', '2024-09-01', 'Perú', 'Historia', 'Español', 1),('Luis Silva', '5454 Hickory St', '2024-09-01', 'Brasil', 'Literatura', 'Portugués', 2),('Emilia Torres', '5555 Sequoia St', '2024-09-01', 'Chile', 'Ingeniería', 'Español', 3),('Sergio Ramirez', '5656 Pine St', '2024-09-01', 'México', 'Derecho', 'Español', 4),
('Isabella Cruz', '5757 Oak St', '2024-09-01', 'Argentina', 'Economía', 'Español', 5),('Benjamín López', '5858 Elm St', '2024-09-01', 'Colombia', 'Matemáticas', 'Español', 1),('Emma Blanco', '5959 Maple St', '2024-09-01', 'España', 'Ciencias Políticas', 'Español', 2),('Carlos Pérez', '6060 Birch St', '2024-09-01', 'México', 'Historia', 'Español', 3),
('Marta Garcia', '6161 Cedar St', '2024-09-01', 'España', 'Medicina', 'Español', 4),('Lucía Hernández', '6262 Spruce St', '2024-09-01', 'Chile', 'Ingeniería', 'Español', 5),('Mateo Diaz', '6363 Pine St', '2024-09-01', 'Perú', 'Filosofía', 'Español', 1),('Isabel Martin', '6464 Oak St', '2024-09-01', 'Brasil', 'Química', 'Portugués', 2),
('Sofía Romero', '6565 Elm St', '2024-09-01', 'Argentina', 'Literatura', 'Español', 3),('Lucas Moreno', '6666 Maple St', '2024-09-01', 'México', 'Derecho', 'Español', 4),('Gabriela Ortiz', '6767 Birch St', '2024-09-01', 'España', 'Ciencias de la Computación', 'Español', 5),('Joaquín Rojas', '6868 Cedar St', '2024-09-01', 'Chile', 'Medicina', 'Español', 1),
('Amanda Ruiz', '6969 Spruce St', '2024-09-01', 'Perú', 'Ingeniería', 'Español', 2),('David Flores', '7070 Redwood St', '2024-09-01', 'México', 'Historia', 'Español', 3),('Eva Castillo', '7171 Palm St', '2024-09-01', 'España', 'Matemáticas', 'Español', 4),('Oscar Herrera', '7272 Cypress St', '2024-09-01', 'Colombia', 'Química', 'Español', 5),
('Julia Mendoza', '7373 Willow St', '2024-09-01', 'Argentina', 'Economía', 'Español', 1),('Jorge Vargas', '7474 Hickory St', '2024-09-01', 'Chile', 'Ingeniería', 'Español', 2),('Mariana Ramirez', '7575 Sequoia St', '2024-09-01', 'Brasil', 'Derecho', 'Portugués', 3),('Alejandro Molina', '7676 Pine St', '2024-09-01', 'España', 'Literatura', 'Español', 4),
('Diana Aguilar', '7777 Oak St', '2024-09-01', 'México', 'Ciencias Políticas', 'Español', 5),('Manuel Cruz', '7878 Elm St', '2024-09-01', 'Perú', 'Ingeniería', 'Español', 1),('Eva Fernández', '7979 Maple St', '2024-09-01', 'Colombia', 'Matemáticas', 'Español', 2),('Julian Ortega', '8080 Birch St', '2024-09-01', 'Argentina', 'Historia', 'Español', 3),
('Patricia Torres', '8181 Cedar St', '2024-09-01', 'Chile', 'Filosofía', 'Español', 4),('Felipe Rojas', '8282 Spruce St', '2024-09-01', 'México', 'Medicina', 'Español', 5),('Daniela Pérez', '8383 Pine St', '2024-09-01', 'España', 'Química', 'Español', 1),('Tomás Santos', '8484 Oak St', '2024-09-01', 'Brasil', 'Ingeniería', 'Portugués', 2),
('Carla Hernández', '8585 Elm St', '2024-09-01', 'Argentina', 'Derecho', 'Español', 3),('Pablo Alvarez', '8686 Maple St', '2024-09-01', 'Chile', 'Economía', 'Español', 4),('Nicolás Romero', '8787 Birch St', '2024-09-01', 'Perú', 'Ciencias de la Computación', 'Español', 5),('Isabella Flores', '8888 Cedar St', '2024-09-01', 'México', 'Matemáticas', 'Español', 1),
('Gabriel Rivas', '8989 Spruce St', '2024-09-01', 'España', 'Filosofía', 'Español', 2),('Laura Reyes', '9090 Redwood St', '2024-09-01', 'Colombia', 'Química', 'Español', 3),('Juan García', '9191 Palm St', '2024-09-01', 'Argentina', 'Historia', 'Español', 4),('Emma Martínez', '9292 Cypress St', '2024-09-01', 'Chile', 'Ingeniería', 'Español', 5),
('Lucas Díaz', '9393 Willow St', '2024-09-01', 'México', 'Derecho', 'Español', 1),('Valentina Morales', '9494 Hickory St', '2024-09-01', 'Perú', 'Economía', 'Español', 2),('Sebastián Sánchez', '9595 Sequoia St', '2024-09-01', 'Brasil', 'Literatura', 'Portugués', 3),('Sofía Ortiz', '9696 Pine St', '2024-09-01', 'España', 'Ingeniería', 'Español', 4),
('Javier Herrera', '9797 Oak St', '2024-09-01', 'Chile', 'Medicina', 'Español', 5),('Fernanda Rodríguez', '9898 Elm St', '2024-09-01', 'México', 'Matemáticas', 'Español', 1),('Carlos Gómez', '9999 Maple St', '2024-09-01', 'Argentina', 'Filosofía', 'Español', 2),('Martina Torres', '10000 Birch St', '2024-09-01', 'Colombia', 'Química', 'Español', 3),
('David Martínez', '10101 Cedar St', '2024-09-01', 'España', 'Historia', 'Español', 4),('Elena Romero', '10202 Spruce St', '2024-09-01', 'Chile', 'Ingeniería', 'Español', 5),('Luciana Paredes', '1010 Sun St', '2024-09-01', 'Perú', 'Ingeniería', 'Español', 2),('Matías Fernández', '1020 Moon St', '2024-09-01', 'Argentina', 'Medicina', 'Español', 3),
('Laura González', '1030 Star St', '2024-09-01', 'Colombia', 'Matemáticas', 'Español', 4),('Hugo Martínez', '1040 Sky St', '2024-09-01', 'España', 'Derecho', 'Español', 5),('Ana López', '1050 Cloud St', '2024-09-01', 'México', 'Economía', 'Español', 1),('Elena Ramos', '1060 Tree St', '2024-09-01', 'Chile', 'Filosofía', 'Español', 2),
('Carlos Ruiz', '1070 River St', '2024-09-01', 'Brasil', 'Química', 'Portugués', 3),('Lucas Herrera', '1080 Mountain St', '2024-09-01', 'Argentina', 'Literatura', 'Español', 4),('Diana García', '1090 Valley St', '2024-09-01', 'Colombia', 'Ingeniería', 'Español', 5),('Sofía Pérez', '1100 Ocean St', '2024-09-01', 'España', 'Medicina', 'Español', 1),
('Tomás Jiménez', '1110 Forest St', '2024-09-01', 'México', 'Matemáticas', 'Español', 2),('Lucía Torres', '1120 Desert St', '2024-09-01', 'Perú', 'Derecho', 'Español', 3),('María Rodríguez', '1130 Beach St', '2024-09-01', 'Chile', 'Economía', 'Español', 4),('Andrés González', '1140 Hill St', '2024-09-01', 'Brasil', 'Filosofía', 'Portugués', 5),
('Isabela Santos', '1150 Lake St', '2024-09-01', 'Argentina', 'Química', 'Español', 1),('Sebastián Moreno', '1160 Stream St', '2024-09-01', 'Colombia', 'Literatura', 'Español', 2),('Valentina Castro', '1170 Meadow St', '2024-09-01', 'España', 'Ingeniería', 'Español', 3),('Gabriel Mendoza', '1180 Ridge St', '2024-09-01', 'México', 'Medicina', 'Español', 4),
('Emma Silva', '1190 Park St', '2024-09-01', 'Perú', 'Matemáticas', 'Español', 5),('Juan Morales', '1200 Grove St', '2024-09-01', 'Chile', 'Derecho', 'Español', 1),('Laura Ortiz', '1210 Plaza St', '2024-09-01', 'Brasil', 'Economía', 'Portugués', 2),('Mia Navarro', '1220 Terrace St', '2024-09-01', 'Argentina', 'Filosofía', 'Español', 3),
('Alejandro Díaz', '1230 Lane St', '2024-09-01', 'Colombia', 'Química', 'Español', 4),('Camila Cruz', '1240 Drive St', '2024-09-01', 'España', 'Literatura', 'Español', 5),('Martín Vega', '1250 Boulevard St', '2024-09-01', 'México', 'Ingeniería', 'Español', 1),('Olivia Rojas', '1260 Court St', '2024-09-01', 'Perú', 'Medicina', 'Español', 2),
('Fernando Aguilar', '1270 Circle St', '2024-09-01', 'Chile', 'Matemáticas', 'Español', 3),('Daniella Romero', '1280 Square St', '2024-09-01', 'Brasil', 'Derecho', 'Portugués', 4),('David García', '1290 Avenue St', '2024-09-01', 'Argentina', 'Economía', 'Español', 5),('Luciana Ortiz', '1300 Road St', '2024-09-01', 'Colombia', 'Filosofía', 'Español', 1),
('Ricardo López', '1310 Street St', '2024-09-01', 'España', 'Química', 'Español', 2),('María Fernández', '1320 Path St', '2024-09-01', 'México', 'Literatura', 'Español', 3),('Santiago Ruiz', '1330 Way St', '2024-09-01', 'Perú', 'Ingeniería', 'Español', 4),('Sofía Moreno', '1340 Trail St', '2024-09-01', 'Chile', 'Medicina', 'Español', 5),
('Lucas Castro', '1350 Alley St', '2024-09-01', 'Brasil', 'Matemáticas', 'Portugués', 1),('Emilia Vega', '1360 Highway St', '2024-09-01', 'Argentina', 'Derecho', 'Español', 2),('Juan Gómez', '1370 Parkway St', '2024-09-01', 'Colombia', 'Economía', 'Español', 3),('Daniela Sánchez', '1380 Expressway St', '2024-09-01', 'España', 'Filosofía', 'Español', 4),
('Mateo Romero', '1390 Beltway St', '2024-09-01', 'México', 'Química', 'Español', 5),('Julia Ramírez', '1400 Lane St', '2024-09-01', 'Perú', 'Literatura', 'Español', 1),('Isabel Díaz', '1410 Drive St', '2024-09-01', 'Chile', 'Ingeniería', 'Español', 2),('Diego Mendoza', '1420 Boulevard St', '2024-09-01', 'Brasil', 'Medicina', 'Portugués', 3),
('Victoria Castro', '1430 Court St', '2024-09-01', 'Argentina', 'Matemáticas', 'Español', 4),('Gabriel Ortiz', '1440 Circle St', '2024-09-01', 'Colombia', 'Derecho', 'Español', 5),('Mia Ruiz', '1450 Square St', '2024-09-01', 'España', 'Economía', 'Español', 1),('Juan Pérez', '1460 Avenue St', '2024-09-01', 'México', 'Filosofía', 'Español', 2),
('Camila Ramírez', '1470 Road St', '2024-09-01', 'Perú', 'Química', 'Español', 3),('Lucas Fernández', '1480 Street St', '2024-09-01', 'Chile', 'Literatura', 'Español', 4),('Daniela Cruz', '1490 Path St', '2024-09-01', 'Brasil', 'Ingeniería', 'Portugués', 5),('Sebastián Vega', '1500 Way St', '2024-09-01', 'Argentina', 'Medicina', 'Español', 1),
('Valentina López', '1510 Trail St', '2024-09-01', 'Colombia', 'Matemáticas', 'Español', 2),('Diego Ruiz', '1520 Alley St', '2024-09-01', 'España', 'Derecho', 'Español', 3),('Elena García', '1530 Highway St', '2024-09-01', 'México', 'Economía', 'Español', 4),('Ana Santos', '1540 Parkway St', '2024-09-01', 'Perú', 'Filosofía', 'Español', 5),
('Martín Ortiz', '1550 Expressway St', '2024-09-01', 'Chile', 'Química', 'Español', 1),('Isabela Ramírez', '1560 Beltway St', '2024-09-01', 'Brasil', 'Literatura', 'Portugués', 2),('Alejandro Pérez', '1570 Lane St', '2024-09-01', 'Argentina', 'Ingeniería', 'Español', 3),('Lucía Ruiz', '1580 Drive St', '2024-09-01', 'Colombia', 'Medicina', 'Español', 4),
('Gabriel Ramírez', '1590 Boulevard St', '2024-09-01', 'España', 'Matemáticas', 'Español', 5),('Isabel Gómez', '1600 Court St', '2024-09-01', 'México', 'Derecho', 'Español', 1),('Juan López', '1610 Circle St', '2024-09-01', 'Perú', 'Economía', 'Español', 2),('Mia Mendoza', '1620 Square St', '2024-09-01', 'Chile', 'Filosofía', 'Español', 3),
('Matías García', '1630 Avenue St', '2024-09-01', 'Brasil', 'Química', 'Portugués', 4),('Emilia Fernández', '1640 Road St', '2024-09-01', 'Argentina', 'Literatura', 'Español', 5),('Diego Ruiz', '1650 Street St', '2024-09-01', 'Colombia', 'Ingeniería', 'Español', 1),('Valentina Ramírez', '1660 Path St', '2024-09-01', 'España', 'Medicina', 'Español', 2),
('Lucas Ortiz', '1670 Way St', '2024-09-01', 'México', 'Matemáticas', 'Español', 3),('María Pérez', '1680 Trail St', '2024-09-01', 'Perú', 'Derecho', 'Español', 4),('Gabriel Ramírez', '1690 Alley St', '2024-09-01', 'Chile', 'Economía', 'Español', 5),('Sofía Ruiz', '1700 Highway St', '2024-09-01', 'Brasil', 'Filosofía', 'Portugués', 1),
('Sebastián Gómez', '1710 Parkway St', '2024-09-01', 'Argentina', 'Química', 'Español', 2),('Lucía López', '1720 Expressway St', '2024-09-01', 'Colombia', 'Literatura', 'Español', 3),('Mateo Fernández', '1730 Beltway St', '2024-09-01', 'España', 'Ingeniería', 'Español', 4),('Ana Ruiz', '1740 Lane St', '2024-09-01', 'México', 'Medicina', 'Español', 5);

INSERT INTO Asignatura (Nombre_A, Creditos) VALUES
('Matemáticas Avanzadas', 6),('Física Cuántica', 5),('Química Orgánica', 4),('Biología Molecular', 6),('Ingeniería de Software', 5),('Economía Internacional', 4),
('Derecho Constitucional', 6),('Literatura Inglesa', 5),('Historia del Arte', 4),('Filosofía Contemporánea', 6),('Sociología Urbana', 5),('Psicología Clínica', 4),
('Marketing Digital', 6),('Gestión Financiera', 5),('Recursos Humanos', 4),('Administración de Empresas', 6),('Contabilidad Avanzada', 5),('Comunicación Social', 4),
('Periodismo Investigativo', 6),('Relaciones Internacionales', 5),('Ingeniería Civil', 4),('Electrónica y Comunicaciones', 6),('Inteligencia Artificial', 5),
('Redes y Seguridad', 4),('Bases de Datos', 6),('Desarrollo Web', 5),('Algoritmos y Estructuras de Datos', 4),('Programación Orientada a Objetos', 6),
('Ingeniería Ambiental', 5),('Ciencias de la Computación', 4),('Bioquímica', 6),('Microbiología', 5),('Genética', 4),('Neurociencia', 6),('Ecología', 5),('Botánica', 4),
('Zoología', 6),('Antropología Cultural', 5),('Arqueología', 4),('Geografía Humana', 6),('Historia Moderna', 5),('Historia Antigua', 4),('Estudios de Género', 6),
('Teoría Política', 5),('Derecho Penal', 4),('Derecho Mercantil', 6),('Matemáticas Discretas', 5),('Probabilidad y Estadística', 4);

INSERT IGNORE INTO Extranjero_Asignatura (Id_Est, Id_Asi)
SELECT
    students.Id_Est,
    a.Id_Asi
FROM
    (SELECT 
         e.Id_Est,
         @row_num := IF(@prev_id = e.Id_Universidad, @row_num + 1, 1) AS row_num,
         @prev_id := e.Id_Universidad
     FROM
         Extranjero e
     CROSS JOIN
         (SELECT @row_num := 0, @prev_id := NULL) AS vars
     ORDER BY e.Id_Universidad, e.Id_Est) AS students
JOIN
    (SELECT Id_Asi FROM Asignatura) AS a
ON students.row_num <= (SELECT COUNT(*) FROM Asignatura WHERE Id_Asi <= a.Id_Asi);

COMMIT;


select * FROM Extranjero_Asignatura;
Select * FROM Universidad;
Select * FROM Extranjero;
Select * FROM Asignatura;

-- Inicio insersiones e indices
select * from Extranjero where Carrera = "Informatica";

create index i_carrera on Extranjero (Carrera);

select * from Extranjero where Carrera = "Informatica";

show index from Extranjero;
-- Fin insersiones e indices

-- Reemplazar id_consultado	por el codigo de la materia de interes
SELECT
	cantidad_estudiantes
FROM
	Asignatura
WHERE
	Asignatura.Id_Asi = id_consultado;

-- Muestra todos los datos de los estudiantes con su cartavideo
SELECT
	*
FROM
	Chileno_CartaVideo;
