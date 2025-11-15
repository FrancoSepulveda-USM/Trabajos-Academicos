Integrantes: Franco Sepulveda, Felipe Duran
Paralelo: 201, 200

A la hora de importar las tablas(datos de los .csv) al DBMS, lo hicimos con los siguientes tipos de datos: 

-Tabla series: 
	id INT                         --NO permite valores nulos--   CLAVE PRIMARIA
	Title NVARCHAR(100)            --NO permite valores nulos--
	Episodes SMALLINT              --SI permite valores nulos--
	Year NVARCHAR(50)              --SI permite valores nulos--
	Original_channel NVARCHAR(200) --SI permite valores nulos--
	American_company NVARCHAR(100) --SI permite valores nulos--
	Note NVARCHAR(100)             --SI permite valores nulos--
	Technique NVARCHAR(200)        --SI permite valores nulos--
	IMDb DECIMAL(4,1)              --SI permite valores nulos--
	Google_users NVARCHAR(50)      --SI permite valores nulos--

-Tabla final_movies: 
	Title NVARCHAR(100)            --NO permite valores nulos--
	Released_year decimal(6,1)     --SI permite valores nulos--
	Rated_class NVARCHAR(50)       --SI permite valores nulos--
	Run_time NVARCHAR(50)          --SI permite valores nulos--
	Stars DECIMAL(4,1)             --SI permite valores nulos--
	Total_ratings NVARCHAR(50)     --SI permite valores nulos--
	Genre NVARCHAR(50)             --SI permite valores nulos--
	Summary NVARCHAR(500)          --SI permite valores nulos--
	
	
Para la realizacion de las consultas solicitadas se realizaron dos tablas: 

--Tabla creada para que las peliculas tengan un id asociado, ya que inicialmente no tenian
--(Se insertan todos los datos de la tabla final_movies)

create table peliculas(
    id INT IDENTITY(1,1) not null primary key,
    Title NVARCHAR(100) not null,
    Released_year SMALLINT default null,
    Rated_class NVARCHAR(50) default null,
    Run_time NVARCHAR(50) default null,
    Stars DECIMAL(4,1) default null,
    Total_ratings NVARCHAR(50) default null,
    Genre NVARCHAR(50) default null,
    Summary NVARCHAR(500) default null
)

--Tabla con las peliculas y series animadas, alojando su tipo('pelicula' o 'serie'), a su vez aloja los 
--id(id_serie,id_pelicula) que se relacionan con las tablas originales(foraneas). 

create table series_y_peliculas(
    id INT IDENTITY(1,1) not null primary key,
    title NVARCHAR(100) not null,
    tipo NVARCHAR(50) not null,
    year NVARCHAR(50) default null,
    id_serie INT default null,
    id_pelicula INT default null,
    foreign key (id_pelicula) references peliculas(id),
    foreign key (id_serie) references series(id)
)

Para la realizacion de la tarea se uso la herramienta: SQL Server Management Studio 20

version: 20.0.70.0