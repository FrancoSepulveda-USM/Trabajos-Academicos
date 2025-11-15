-- phpMyAdmin SQL Dump
-- version 5.2.1
-- https://www.phpmyadmin.net/
--
-- Servidor: 127.0.0.1
-- Tiempo de generación: 14-05-2024 a las 05:25:50
-- Versión del servidor: 10.4.32-MariaDB
-- Versión de PHP: 8.2.12

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Base de datos: `hola`
--

DELIMITER $$
--
-- Procedimientos
--
CREATE DEFINER=`root`@`localhost` PROCEDURE `Consultar_rut` (IN `rut_cliente` INT(10) UNSIGNED)   SELECT habitaciones.Tipo , reserva.N_habitacion, reserva.Fecha_inicial, reserva.Fecha_final FROM reserva, habitaciones WHERE (reserva.Validez = 1 AND reserva.rut = rut_cliente AND habitaciones.N_habitacion = reserva.N_habitacion)$$

CREATE DEFINER=`root`@`localhost` PROCEDURE `Disponibilidad_update` (IN `hab` INT(15), IN `Fi` DATE, IN `Ff` DATE)   SELECT COUNT(*) AS num_reservas, reserva.id_reserva as id
FROM reserva
WHERE reserva.N_habitacion = hab
AND ((Fi BETWEEN reserva.Fecha_inicial AND reserva.Fecha_final)
    OR (Ff BETWEEN reserva.Fecha_inicial AND reserva.Fecha_final)
    OR (reserva.Fecha_inicial BETWEEN Fi AND Ff)
    OR (reserva.Fecha_final BETWEEN Fi AND Ff))
AND reserva.Validez = 1$$

CREATE DEFINER=`root`@`localhost` PROCEDURE `Eliminar_cliente` (IN `id_ingresado` INT(10) UNSIGNED)   BEGIN
    DELETE FROM reserva_tour WHERE reserva_tour.id_reserva = id_ingresado;

    DELETE FROM reserva WHERE reserva.id_reserva = id_ingresado;
END$$

CREATE DEFINER=`root`@`localhost` PROCEDURE `Get_idReserva` (IN `rut_ingresado` INT, IN `F_Inicial_ingresada` DATE, IN `F_Final_ingresada` DATE, IN `num_ingresado` INT)   SELECT reserva.id_reserva as id from reserva where (reserva.rut = rut_ingresado AND reserva.Fecha_inicial = F_Inicial_ingresada AND reserva.Fecha_final = F_Final_ingresada AND reserva.N_habitacion = num_ingresado)$$

CREATE DEFINER=`root`@`localhost` PROCEDURE `Get_idReserva_habitacion` (IN `habitacion_ingresada` INT(10) UNSIGNED, IN `fecha_ingresada` DATE)   SELECT reserva.id_reserva FROM reserva WHERE ((fecha_ingresada BETWEEN reserva.Fecha_inicial AND reserva.Fecha_final) AND (reserva.N_habitacion = habitacion_ingresada ) AND (reserva.Validez = 1))$$

CREATE DEFINER=`root`@`localhost` PROCEDURE `Get_tours` (IN `rut_ingresado` INT(15) UNSIGNED)   SELECT 
tours.Fecha, tours.Nombre, tours.Precio ,reserva.N_habitacion, reserva_tour.id_reserva_tour
FROM 
habitaciones, reserva,reserva_tour
WHERE
(reserva.id_reserva = reserva_tour.id_reserva) AND (reserva_tour.validez_tour = 1) AND (reserva.rut = rut_ingresado) AND (tours.id_tour = reserva_tour.id_tour)$$

CREATE DEFINER=`root`@`localhost` PROCEDURE `Insercion_reservas` (IN `rut_cliente` INT(15) UNSIGNED, IN `F_inicial` DATE, IN `F_final` DATE, IN `num` INT(10) UNSIGNED)   INSERT INTO reserva (N_habitacion, rut,Fecha_inicial,Fecha_final) VALUES (num, rut_cliente,F_inicial,F_final)$$

CREATE DEFINER=`root`@`localhost` PROCEDURE `Revisar_disponibilidad` (IN `F_inicial` DATE, IN `F_final` DATE, IN `Num` INT)   SELECT COUNT(*) AS num_reservas
FROM ocupadas
WHERE ocupadas.N_habitacion = num
AND ((F_inicial BETWEEN ocupadas.Fecha_inicial AND ocupadas.Fecha_final)
    OR (F_final BETWEEN ocupadas.Fecha_inicial AND ocupadas.Fecha_final)
    OR (ocupadas.Fecha_inicial BETWEEN F_inicial AND F_final)
    OR (ocupadas.Fecha_final BETWEEN F_inicial AND F_final))$$

CREATE DEFINER=`root`@`localhost` PROCEDURE `tours_checkout` (IN `id_ingresado` INT(10) UNSIGNED, IN `fecha_ingresada` DATE)   SELECT 
DISTINCT reserva_tour.id_tour, tours.Precio,tours.Nombre
FROM
reserva,reserva_tour, tours
WHERE
((reserva_tour.id_tour=tours.id_tour) AND (reserva_tour.id_reserva = id_ingresado) AND (tours.Fecha<=fecha_ingresada) AND 
(reserva.Fecha_inicial <= tours.Fecha) AND (reserva.id_reserva=id_ingresado))$$

CREATE DEFINER=`root`@`localhost` PROCEDURE `Update_reserva` (IN `id_ingresado` INT, IN `fecha_inicial_ingresada` DATE, IN `fecha_final_ingresada` DATE, IN `num_ingresado` INT)   UPDATE reserva
SET reserva.Fecha_inicial = fecha_inicial_ingresada, reserva.Fecha_final= fecha_final_ingresada, reserva.N_habitacion = num_ingresado
WHERE reserva.id_reserva = id_ingresado$$

DELIMITER ;

-- --------------------------------------------------------

--
-- Estructura Stand-in para la vista `checkout`
-- (Véase abajo para la vista actual)
--
CREATE TABLE `checkout` (
`N_habitacion` int(10)
,`rut` int(30)
,`id_reserva` int(10)
,`Fecha_inicial` date
,`Fecha_final` date
,`Monto_pagado` int(15) unsigned
,`Calificacion` int(3)
,`Tipo` varchar(50)
);

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `habitaciones`
--

CREATE TABLE `habitaciones` (
  `N_habitacion` int(10) NOT NULL,
  `Tipo` varchar(50) NOT NULL,
  `Precio` int(15) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Volcado de datos para la tabla `habitaciones`
--

INSERT INTO `habitaciones` (`N_habitacion`, `Tipo`, `Precio`) VALUES
(1, 'single', 100000),
(2, 'single', 100000),
(3, 'single', 100000),
(4, 'single', 100000),
(5, 'single', 100000),
(6, 'single', 100000),
(7, 'single', 100000),
(8, 'single', 100000),
(9, 'single', 100000),
(10, 'single', 100000),
(11, 'single', 100000),
(12, 'single', 100000),
(13, 'double', 150000),
(14, 'double', 150000),
(15, 'double', 150000),
(16, 'double', 150000),
(17, 'double', 150000),
(18, 'double', 150000),
(19, 'double', 150000),
(20, 'double', 150000),
(21, 'double', 150000),
(22, 'double', 150000),
(23, 'double', 150000),
(24, 'double', 150000),
(25, 'king', 200000),
(26, 'king', 200000),
(27, 'king', 200000),
(28, 'king', 200000),
(29, 'king', 200000),
(30, 'king', 200000),
(31, 'king', 200000),
(32, 'king', 200000),
(33, 'king', 200000),
(34, 'king', 200000),
(35, 'king', 200000),
(36, 'king', 200000);

-- --------------------------------------------------------

--
-- Estructura Stand-in para la vista `ocupadas`
-- (Véase abajo para la vista actual)
--
CREATE TABLE `ocupadas` (
`N_habitacion` int(10)
,`Fecha_inicial` date
,`Fecha_final` date
,`Tipo` varchar(50)
);

-- --------------------------------------------------------

--
-- Estructura Stand-in para la vista `reportes`
-- (Véase abajo para la vista actual)
--
CREATE TABLE `reportes` (
`N_habitacion` int(10)
,`Fecha_final` date
,`Total_tours` int(15)
,`Calificacion` int(3)
,`Tipo` varchar(50)
);

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `reserva`
--

CREATE TABLE `reserva` (
  `id_reserva` int(10) NOT NULL,
  `N_habitacion` int(10) NOT NULL,
  `rut` int(30) NOT NULL,
  `Fecha_inicial` date NOT NULL,
  `Fecha_final` date NOT NULL,
  `Validez` tinyint(10) NOT NULL,
  `Calificacion` int(3) DEFAULT NULL,
  `Monto_pagado` int(15) UNSIGNED DEFAULT NULL,
  `Total_tours` int(15) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Volcado de datos para la tabla `reserva`
--

INSERT INTO `reserva` (`id_reserva`, `N_habitacion`, `rut`, `Fecha_inicial`, `Fecha_final`, `Validez`, `Calificacion`, `Monto_pagado`, `Total_tours`) VALUES
(17, 32, 19455782, '2024-05-16', '2024-05-23', 0, 9, 1452000, 52000),
(18, 6, 20145689, '2024-05-14', '2024-05-16', 0, 3, 200000, 0),
(19, 13, 17106458, '2024-05-22', '2024-05-25', 1, NULL, NULL, NULL),
(20, 25, 24458987, '2024-05-13', '2024-05-22', 0, 8, 1852000, 52000),
(21, 36, 16475235, '2024-05-26', '2024-05-31', 1, NULL, NULL, NULL),
(22, 31, 18468523, '2024-05-17', '2024-05-23', 1, NULL, NULL, NULL),
(23, 34, 19235789, '2024-05-13', '2024-05-17', 1, NULL, NULL, NULL),
(25, 36, 12153487, '2024-05-08', '2024-05-23', 1, NULL, NULL, NULL),
(26, 14, 14568742, '2024-05-13', '2024-05-22', 0, 2, 1350000, 0),
(28, 20, 19745862, '2024-05-17', '2024-05-24', 1, NULL, NULL, NULL),
(29, 21, 21142562, '2024-05-15', '2024-05-24', 1, NULL, NULL, NULL),
(30, 22, 21245689, '2024-05-17', '2024-05-19', 1, NULL, NULL, NULL),
(31, 11, 18456237, '2024-05-28', '2024-05-31', 1, NULL, NULL, NULL),
(32, 4, 17429813, '2024-05-15', '2024-05-23', 1, NULL, NULL, NULL),
(33, 27, 15281113, '2024-05-24', '2024-05-27', 1, NULL, NULL, NULL),
(35, 17, 17985621, '2024-05-14', '2024-05-17', 1, NULL, NULL, NULL),
(36, 32, 17564231, '2024-05-24', '2024-05-27', 0, 4, 600000, 0),
(37, 32, 14236544, '2024-05-29', '2024-05-30', 1, NULL, NULL, NULL),
(38, 36, 36124568, '2024-05-24', '2024-05-25', 1, NULL, NULL, NULL),
(40, 27, 12457845, '2024-05-07', '2024-05-23', 1, NULL, NULL, NULL),
(41, 1, 17548235, '2024-05-09', '2024-05-18', 0, 8, 920000, 20000);

--
-- Disparadores `reserva`
--
DELIMITER $$
CREATE TRIGGER `disponible` BEFORE UPDATE ON `reserva` FOR EACH ROW BEGIN
    IF NEW.Calificacion IS NOT NULL AND NEW.Monto_pagado IS NOT NULL THEN
        SET NEW.Validez = 0;
    END IF;
END
$$
DELIMITER ;
DELIMITER $$
CREATE TRIGGER `valido` BEFORE INSERT ON `reserva` FOR EACH ROW BEGIN
    SET NEW.Validez = 1;
END
$$
DELIMITER ;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `reserva_tour`
--

CREATE TABLE `reserva_tour` (
  `id_reserva_tour` int(10) NOT NULL,
  `id_reserva` int(10) NOT NULL,
  `id_tour` int(10) NOT NULL,
  `validez_tour` tinyint(10) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Disparadores `reserva_tour`
--
DELIMITER $$
CREATE TRIGGER `set_validez` BEFORE INSERT ON `reserva_tour` FOR EACH ROW BEGIN
    SET NEW.validez_tour = 1;
END
$$
DELIMITER ;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `tours`
--

CREATE TABLE `tours` (
  `id_tour` int(10) NOT NULL,
  `Nombre` varchar(60) NOT NULL,
  `Lugar` varchar(60) NOT NULL,
  `Transporte` varchar(60) NOT NULL,
  `Fecha` date NOT NULL,
  `Precio` int(15) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Volcado de datos para la tabla `tours`
--

INSERT INTO `tours` (`id_tour`, `Nombre`, `Lugar`, `Transporte`, `Fecha`, `Precio`) VALUES
(1, 'Volcan Osorno', 'Osorno', 'Bus', '2024-05-16', 15000),
(2, 'Volcan Osorno', 'Osorno', 'Bus', '2024-05-22', 15000),
(3, 'Volcan Osorno', 'Osorno', 'Bus', '2024-05-24', 15000),
(4, 'Visita isla Chiloe', 'Chiloe', 'Transbordador y bus', '2024-05-22', 20000),
(5, 'Visita isla Chiloe', 'Chiloe', 'Transbordador y bus', '2024-05-18', 20000),
(6, 'Visita isla Chiloe', 'Chiloe', 'Transbordador y bus', '2024-05-23', 20000),
(7, 'Visita ciudad Puerto Varas', 'Puerto Varas', 'Bus', '2024-05-19', 17000),
(8, 'Visita ciudad Puerto Varas', 'Puerto Varas', 'Bus', '2024-05-21', 17000),
(9, 'Visita ciudad Puerto Varas', 'Puerto Varas', 'Bus', '2024-05-23', 17000);

-- --------------------------------------------------------

--
-- Estructura para la vista `checkout`
--
DROP TABLE IF EXISTS `checkout`;

CREATE ALGORITHM=UNDEFINED DEFINER=`root`@`localhost` SQL SECURITY DEFINER VIEW `checkout`  AS SELECT `reserva`.`N_habitacion` AS `N_habitacion`, `reserva`.`rut` AS `rut`, `reserva`.`id_reserva` AS `id_reserva`, `reserva`.`Fecha_inicial` AS `Fecha_inicial`, `reserva`.`Fecha_final` AS `Fecha_final`, `reserva`.`Monto_pagado` AS `Monto_pagado`, `reserva`.`Calificacion` AS `Calificacion`, `habitaciones`.`Tipo` AS `Tipo` FROM (`reserva` join `habitaciones`) WHERE `reserva`.`Validez` = 0 AND `reserva`.`N_habitacion` = `habitaciones`.`N_habitacion` ;

-- --------------------------------------------------------

--
-- Estructura para la vista `ocupadas`
--
DROP TABLE IF EXISTS `ocupadas`;

CREATE ALGORITHM=UNDEFINED DEFINER=`root`@`localhost` SQL SECURITY DEFINER VIEW `ocupadas`  AS SELECT `reserva`.`N_habitacion` AS `N_habitacion`, `reserva`.`Fecha_inicial` AS `Fecha_inicial`, `reserva`.`Fecha_final` AS `Fecha_final`, `habitaciones`.`Tipo` AS `Tipo` FROM (`reserva` join `habitaciones`) WHERE `reserva`.`Validez` = 1 AND `reserva`.`N_habitacion` = `habitaciones`.`N_habitacion` ;

-- --------------------------------------------------------

--
-- Estructura para la vista `reportes`
--
DROP TABLE IF EXISTS `reportes`;

CREATE ALGORITHM=UNDEFINED DEFINER=`root`@`localhost` SQL SECURITY DEFINER VIEW `reportes`  AS SELECT `reserva`.`N_habitacion` AS `N_habitacion`, `reserva`.`Fecha_final` AS `Fecha_final`, `reserva`.`Total_tours` AS `Total_tours`, `reserva`.`Calificacion` AS `Calificacion`, `habitaciones`.`Tipo` AS `Tipo` FROM (`reserva` join `habitaciones`) WHERE `reserva`.`Validez` = 0 AND `reserva`.`N_habitacion` = `habitaciones`.`N_habitacion` ;

--
-- Índices para tablas volcadas
--

--
-- Indices de la tabla `habitaciones`
--
ALTER TABLE `habitaciones`
  ADD PRIMARY KEY (`N_habitacion`);

--
-- Indices de la tabla `reserva`
--
ALTER TABLE `reserva`
  ADD PRIMARY KEY (`id_reserva`),
  ADD KEY `N_habitacion` (`N_habitacion`);

--
-- Indices de la tabla `reserva_tour`
--
ALTER TABLE `reserva_tour`
  ADD PRIMARY KEY (`id_reserva_tour`),
  ADD KEY `id_reserva` (`id_reserva`),
  ADD KEY `id_tour` (`id_tour`);

--
-- Indices de la tabla `tours`
--
ALTER TABLE `tours`
  ADD PRIMARY KEY (`id_tour`);

--
-- AUTO_INCREMENT de las tablas volcadas
--

--
-- AUTO_INCREMENT de la tabla `habitaciones`
--
ALTER TABLE `habitaciones`
  MODIFY `N_habitacion` int(10) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=37;

--
-- AUTO_INCREMENT de la tabla `reserva`
--
ALTER TABLE `reserva`
  MODIFY `id_reserva` int(10) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=42;

--
-- AUTO_INCREMENT de la tabla `reserva_tour`
--
ALTER TABLE `reserva_tour`
  MODIFY `id_reserva_tour` int(10) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=27;

--
-- AUTO_INCREMENT de la tabla `tours`
--
ALTER TABLE `tours`
  MODIFY `id_tour` int(10) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=10;

--
-- Restricciones para tablas volcadas
--

--
-- Filtros para la tabla `reserva`
--
ALTER TABLE `reserva`
  ADD CONSTRAINT `reserva_ibfk_1` FOREIGN KEY (`N_habitacion`) REFERENCES `habitaciones` (`N_habitacion`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Filtros para la tabla `reserva_tour`
--
ALTER TABLE `reserva_tour`
  ADD CONSTRAINT `reserva_tour_ibfk_1` FOREIGN KEY (`id_reserva`) REFERENCES `reserva` (`id_reserva`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `reserva_tour_ibfk_2` FOREIGN KEY (`id_tour`) REFERENCES `tours` (`id_tour`) ON DELETE CASCADE ON UPDATE CASCADE;
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
