--Consulta 1.
select title, tipo,year from series_y_peliculas order by year asc


--Consulta 2.
select Title, Episodes from series where Episodes > 100 order by Episodes desc

--Consulta 3. 
select title, tipo from series_y_peliculas


--Consulta 4. 
select  LEFT(year, 4) as Año, count(*) as Cantidad
from series_y_peliculas 
group by LEFT(year, 4) having count(*) > 5
order by Cantidad desc



--Consulta 5.
select Convert(DECIMAL(10, 2), avg(tabla.IMDB)) as Promedio 
from (select p.title, s.IMDB from series s, series_y_peliculas p where p.id_serie = s.id
union ALL
select p.title, s.Stars from peliculas s, series_y_peliculas p where p.id_pelicula = s.id) as tabla


--Consulta 6. 
select p.title, s.Original_channel from series s, series_y_peliculas p where p.id_serie = s.id and s.Original_channel like '%Cartoon%Network%'
union all
select p.title, s.Summary from peliculas s, series_y_peliculas p where p.id_pelicula = s.id and s.Summary like '%Cartoon%Network%'


--Consulta 7. 
select * from(
select Mejores.title as 'Series y peliculas', Mejores.IMDB as Calificacion  from(
(select Tabla.title, Tabla.IMDB from (select TOP 10 p.title, s.IMDB from series s, series_y_peliculas p where p.id_serie = s.id order by IMDB desc) as Tabla)
union ALL
(select tabla.title, tabla.Stars from (select TOP 10 p.title, s.Stars from peliculas s, series_y_peliculas p where p.id_pelicula = s.id order by s.Stars desc) as tabla)) as Mejores
) as Final order by Final.Calificacion desc


--Consulta 8. 
select p.title, s.Google_users from series s, series_y_peliculas p 
where p.id_serie = s.id and cast(REPLACE(s.Google_users,'%','') as int) < 30
order by cast(REPLACE(s.Google_users,'%','') as int) asc
--Peliculas No tiene google users


--Consulta 9. 
select top 5 Mejores.title as 'Series y peliculas', Mejores.IMDB as Calificacion  from(
select Top 10 * from(
(select Tabla.title, Tabla.IMDB from 
(select Top 10 p.title, s.IMDB from series s, series_y_peliculas p where (p.id_serie = s.id and s.Original_channel like '%MTV%') order by IMDB desc) as Tabla)
union ALL
(select tabla.title, tabla.Stars 
from (select TOP 10 p.title, s.Stars from peliculas s, series_y_peliculas p where (p.id_pelicula = s.id and s.Summary like '%Cartoon%Network%') order by s.Stars desc) as tabla)) as G
order by IMDB desc)
as Mejores 


--Consulta 10
BEGIN TRANSACTION;
delete from series_y_peliculas where id_pelicula in(
select Top 10 Peores.id from(
(select tabla.title, tabla.Stars, tabla.id, tabla.tipo 
from (select TOP 10  p.title, s.Stars, s.id, p.tipo from peliculas s, series_y_peliculas p where (p.id_pelicula = s.id and s.Stars is not null) order by s.Stars asc, Released_year asc) 
as tabla)) as Peores)
or
id_serie in(
select Top 10 Peores.id from(
(select Tabla.title, Tabla.IMDB, Tabla.id, Tabla.tipo from 
(select Top 10 p.title, s.IMDB, s.id, p.tipo from series s, series_y_peliculas p where (p.id_serie = s.id and s.IMDB is not null) order by IMDB asc,Episodes asc ) as Tabla))
as Peores)

delete from peliculas where id in(
select top 10 id from peliculas where Genre like 'Animat%'and Stars is not null order by Stars asc, Released_year asc)

delete from series where id in(select top 10 id from series where IMDb is not null  order by IMDb asc, Episodes asc)

COMMIT TRANSACTION;


--Consulta 11.
select Top 1 Capitulos.Title, Capitulos.Episodes from 
(select Episodes, Title from series) as Capitulos order by Episodes desc


--Consulta 12.

--Promedio en horas
select round(sum(Final.resultado)/(select count(Title) from peliculas where Run_time is not null and Run_time != ''),3)  as 'Promedio en horas' from (
--Sacar minutos como horas
select cast(Fin.value as float) / 60 as resultado from(

select P.value from(

select value from peliculas cross apply 
string_split(peliculas.Run_time,'h')) as P where P.value != '' ) as L cross apply string_split(L.value,'m') as Fin where Fin.value != '' and L.value like '%m%' and Fin.value is not null

Union all

--Sacar Horas
select cast(P.value as float) as Hora from(

select value from peliculas cross apply 
string_split(peliculas.Run_time,'h')) as P where P.value != '' and P.value not like '%m%'
) as Final


--Consulta 13. 
select string_Agg(Filtrada.value, ', ') as Generos
from( 
select value from peliculas cross apply 
string_split(peliculas.Genre,'|') group by value) 
as Filtrada 


--Consulta 14.
select peliculas.Title, peliculas.Released_year, peliculas.Rated_class, peliculas.Run_time, peliculas.Stars,
peliculas.Total_ratings, series.Episodes, series.Year, series.Original_channel, series.American_company, series.Technique, series.IMDB, series.Google_users
 from peliculas, series where peliculas.Title = series.Title


--Consulta 15.
select * from peliculas where Title like 'C%' or Title like 'c%'


--Consulta 16. 
--Nombre
select * from(select Title as Nombre, Released_year as Año from peliculas
union all
SELECT title, LEFT(Year, 4) AS Año FROM series) as Tabla order by Año desc

--Cantidad
select count(*) as 'Serie/Pelicula' , Año from(select Title as Nombre, Released_year as Año from peliculas
union all
SELECT title, LEFT(Year, 4) AS Año FROM series) as Tabla group by Año order by Año desc



--Consulta 17. 
select Title as Peliculas_y_series from peliculas
union all
select Title as Series from  series



