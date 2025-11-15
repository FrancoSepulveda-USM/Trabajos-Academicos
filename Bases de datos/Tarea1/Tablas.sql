
create table peliculas(
	id int identity(1,1) not null primary key,
	Title nvarchar(100) not null,
	Released_year smallint default null,
	Rated_class nvarchar(50) default null,
	Run_time nvarchar(50) default null,
	Stars decimal(4,1) default null,
	Total_ratings nvarchar(50) default null,
	Genre nvarchar(50) default null,
	Summary nvarchar(500) default null
)

INSERT INTO peliculas(Title, Released_year, Rated_class, Run_time, Stars, Total_ratings, Genre, Summary)
SELECT Title, Released_year, Rated_class, Run_time, Stars, 
Total_ratings, Genre, Summary
FROM final_movies


--Series y peliculas animadas
create table series_y_peliculas(
	id int not null identity(1,1) primary key,
	title nvarchar(100) not null,
	tipo nvarchar(50) not null,
	year nvarchar(50) default null,
	id_serie int default null,
	id_pelicula int default null,
	foreign key (id_pelicula) references peliculas(id),
	foreign key (id_serie) references series(id)
)

--Insercion series
insert into series_y_peliculas(title, tipo, year, id_serie ) select Title,'Serie' ,Year, id from series
--Insercion peliculas animadas
insert into series_y_peliculas(title, tipo, year, id_pelicula) select Title,'Pelicula' ,Released_year, id from peliculas Where Genre like 'Animat%';

                                   



