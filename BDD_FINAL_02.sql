CREATE DATABASE  IF NOT EXISTS `proyecto_arbol` /*!40100 DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci */ /*!80016 DEFAULT ENCRYPTION='N' */;
USE `proyecto_arbol`;
-- MySQL dump 10.13  Distrib 8.0.43, for Linux (x86_64)
--
-- Host: 127.0.0.1    Database: proyecto_arbol
-- ------------------------------------------------------
-- Server version	8.0.43-0ubuntu0.24.04.1

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!50503 SET NAMES utf8 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Table structure for table `adicciones`
--

DROP TABLE IF EXISTS `adicciones`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `adicciones` (
  `idadicciones` int NOT NULL AUTO_INCREMENT,
  `idregistro` int NOT NULL,
  `ultima_vez` datetime NOT NULL,
  `nombre` varchar(45) NOT NULL,
  PRIMARY KEY (`idadicciones`),
  KEY `fk_adicciones_1_idx` (`idregistro`),
  CONSTRAINT `fk_adicciones_1` FOREIGN KEY (`idregistro`) REFERENCES `registro` (`idregistro`)
) ENGINE=InnoDB AUTO_INCREMENT=2 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `adicciones`
--

LOCK TABLES `adicciones` WRITE;
/*!40000 ALTER TABLE `adicciones` DISABLE KEYS */;
/*!40000 ALTER TABLE `adicciones` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `categoria`
--

DROP TABLE IF EXISTS `categoria`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `categoria` (
  `idcategoria` int NOT NULL AUTO_INCREMENT,
  `nombrecategoria` varchar(45) NOT NULL,
  `arbol_ind` int NOT NULL,
  `tengo_horario` tinyint NOT NULL,
  PRIMARY KEY (`idcategoria`),
  UNIQUE KEY `nombrecategoria_UNIQUE` (`nombrecategoria`)
) ENGINE=InnoDB AUTO_INCREMENT=29 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `categoria`
--

LOCK TABLES `categoria` WRITE;
/*!40000 ALTER TABLE `categoria` DISABLE KEYS */;
INSERT INTO `categoria` VALUES (15,'alimentacion',1,0),(16,'Ejercicio físico',1,1),(17,'Dormir bien ',1,0),(18,'Higiene personal',1,0),(19,'Chequeos médicos',1,0),(20,'Meditación',2,1),(21,'Relaciones sociales',2,0),(22,'Autoestima',2,0),(23,'Escolarizarse',3,1),(24,'Trabajo',3,1),(25,'Organización personal',3,0),(26,'Economía personal',3,0),(27,'Limpieza del hogar',3,1),(28,'papa',3,1);
/*!40000 ALTER TABLE `categoria` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `categoria_eje`
--

DROP TABLE IF EXISTS `categoria_eje`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `categoria_eje` (
  `idcategoria_eje` int NOT NULL AUTO_INCREMENT,
  `nombre_categoria_eje` varchar(45) NOT NULL,
  PRIMARY KEY (`idcategoria_eje`)
) ENGINE=InnoDB AUTO_INCREMENT=10 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `categoria_eje`
--

LOCK TABLES `categoria_eje` WRITE;
/*!40000 ALTER TABLE `categoria_eje` DISABLE KEYS */;
INSERT INTO `categoria_eje` VALUES (1,'Pecho'),(2,'Espalda'),(3,'Hombros'),(4,'Bíceps'),(5,'Tríceps'),(6,'Piernas'),(7,'Glúteos'),(8,'Abdomen'),(9,'Aeróbico');
/*!40000 ALTER TABLE `categoria_eje` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `comidas`
--

DROP TABLE IF EXISTS `comidas`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `comidas` (
  `idcomidas` int NOT NULL AUTO_INCREMENT,
  `nombre_comida` varchar(45) NOT NULL,
  `proteina` double NOT NULL,
  `grasa` double NOT NULL,
  `carbohidrato` double NOT NULL,
  PRIMARY KEY (`idcomidas`)
) ENGINE=InnoDB AUTO_INCREMENT=55 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `comidas`
--

LOCK TABLES `comidas` WRITE;
/*!40000 ALTER TABLE `comidas` DISABLE KEYS */;
INSERT INTO `comidas` VALUES (3,'Pollo a la plancha',31,3.6,0),(4,'Carne vacuna magra',26,7,0),(5,'Pescado blanco',24,2,0),(6,'Salmón',22,12,0),(7,'Atún al natural',23,1,0),(8,'Claras de huevo',11,0.2,0.7),(9,'Huevo entero',13,11,1),(10,'Leche descremada',3.4,0.2,5),(11,'Yogur natural',4,3,6),(12,'Queso fresco',10,7,2),(13,'Avena',13,7,66),(14,'Pan integral',10,4,45),(15,'Arroz blanco',2.7,0.3,28),(16,'Arroz integral',2.6,1,23),(17,'Fideos cocidos',5,1,25),(18,'Papa hervida',2,0.1,17),(19,'Batata asada',2,0.2,20),(20,'Lentejas cocidas',9,0.4,20),(21,'Garbanzos cocidos',8,2,27),(22,'Porotos cocidos',8.5,0.5,23),(23,'Manzana',0.3,0.2,14),(24,'Banana',1,0.3,23),(25,'Naranja',1,0.2,12),(26,'Palta',2,15,9),(27,'Aceite de oliva',0,100,0),(28,'Manteca',0.5,81,0.1),(29,'Nueces',15,65,14),(30,'Almendras',21,50,22),(31,'Maní',25,49,16),(32,'Arvejas cocidas',5,0.4,14),(33,'Espinaca',3,0.4,3),(34,'Zanahoria',1,0.2,10),(35,'Brócoli',3,0.4,7),(36,'Tomate',0.9,0.2,4),(37,'Lechuga',1.4,0.2,2),(38,'Cebolla',1.1,0.1,9),(39,'Aceitunas',1,11,6),(40,'Arándanos',1,0.3,14),(41,'Cereal de desayuno',7,3,75),(42,'Pan blanco',9,4,49),(43,'Galletitas dulces',6,18,68),(44,'Miel',0.3,0,82),(45,'Azúcar',0,0,100),(46,'Helado de crema',3.5,11,22),(47,'Pizza',12,11,33),(48,'Empanada de carne',11,15,24),(49,'Tarta de verdura',8,9,18),(50,'Hamburguesa casera',18,12,0),(51,'Pancho',11,17,4),(52,'Cereal bar',5,9,65),(53,'salmonmonmon',30,5,5),(54,'har',30,5,5);
/*!40000 ALTER TABLE `comidas` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `ejercicio`
--

DROP TABLE IF EXISTS `ejercicio`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `ejercicio` (
  `idejercicio` int NOT NULL AUTO_INCREMENT,
  `nombreejercicio` varchar(45) NOT NULL,
  `idcategoria_eje` int NOT NULL,
  PRIMARY KEY (`idejercicio`),
  KEY `fk_ejercicio_1_idx` (`idcategoria_eje`),
  CONSTRAINT `fk_ejercicio_1` FOREIGN KEY (`idcategoria_eje`) REFERENCES `categoria_eje` (`idcategoria_eje`)
) ENGINE=InnoDB AUTO_INCREMENT=47 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `ejercicio`
--

LOCK TABLES `ejercicio` WRITE;
/*!40000 ALTER TABLE `ejercicio` DISABLE KEYS */;
INSERT INTO `ejercicio` VALUES (1,'Press de banca plano con barra',1),(2,'Press de banca inclinado con mancuernas',1),(3,'Aperturas en banco plano',1),(4,'Fondos en paralelas',1),(5,'Press de pecho en máquina',1),(6,'Dominadas',2),(7,'Remo con barra',2),(8,'Remo con mancuernas',2),(9,'Jalón al pecho en polea',2),(10,'Peso muerto',2),(11,'Press militar con barra',3),(12,'Press Arnold',3),(13,'Elevaciones laterales',3),(14,'Elevaciones frontales',3),(15,'Pájaros (elevación posterior)',3),(16,'Curl de bíceps con barra',4),(17,'Curl alternado con mancuernas',4),(18,'Curl concentrado',4),(19,'Curl en predicador',4),(20,'Curl en polea baja',4),(21,'Fondos entre bancos',5),(22,'Extensión de tríceps en polea',5),(23,'Press francés con barra Z',5),(24,'Patada de tríceps con mancuerna',5),(25,'Copa a una mano',5),(26,'Sentadillas con barra',6),(27,'Prensa de piernas',6),(28,'Zancadas (lunges)',6),(29,'Peso muerto rumano',6),(30,'Extensión de piernas',6),(31,'Curl femoral',6),(32,'Hip thrust',7),(33,'Puente de glúteos',7),(34,'Patada de glúteo en polea',7),(35,'Abducción de cadera en máquina',7),(36,'Peso muerto sumo',7),(37,'Crunch abdominal',8),(38,'Elevación de piernas',8),(39,'Plancha frontal',8),(40,'Plancha lateral',8),(41,'Ab wheel (rueda abdominal)',8),(42,'Cinta (trote o caminata)',9),(43,'Bicicleta fija',9),(44,'Elíptico',9),(45,'Escaladora',9),(46,'Soga (salto de cuerda)',9);
/*!40000 ALTER TABLE `ejercicio` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `examenes`
--

DROP TABLE IF EXISTS `examenes`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `examenes` (
  `idexamenes` int NOT NULL AUTO_INCREMENT,
  `fecha` date NOT NULL,
  `materia` varchar(45) NOT NULL,
  `nota` int DEFAULT NULL,
  `idregistro` int NOT NULL,
  PRIMARY KEY (`idexamenes`),
  KEY `fk_examenes_1_idx` (`idregistro`),
  CONSTRAINT `fk_examenes_1` FOREIGN KEY (`idregistro`) REFERENCES `registro` (`idregistro`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `examenes`
--

LOCK TABLES `examenes` WRITE;
/*!40000 ALTER TABLE `examenes` DISABLE KEYS */;
/*!40000 ALTER TABLE `examenes` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `horario`
--

DROP TABLE IF EXISTS `horario`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `horario` (
  `idhorario` int NOT NULL AUTO_INCREMENT,
  `idregistro` int NOT NULL,
  `rango_ini` time NOT NULL,
  `rango_fin` time NOT NULL,
  `dia` varchar(45) NOT NULL,
  `descripcion` varchar(45) DEFAULT NULL,
  PRIMARY KEY (`idhorario`),
  KEY `fk_horario_1_idx` (`idregistro`),
  CONSTRAINT `fk_horario_1` FOREIGN KEY (`idregistro`) REFERENCES `registro` (`idregistro`)
) ENGINE=InnoDB AUTO_INCREMENT=128 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `horario`
--

LOCK TABLES `horario` WRITE;
/*!40000 ALTER TABLE `horario` DISABLE KEYS */;
INSERT INTO `horario` VALUES (99,7,'22:00:00','06:00:00','entre',NULL),(100,7,'22:00:00','06:00:00','fin',NULL),(101,8,'01:00:00','08:00:00','entre',NULL),(102,8,'01:00:00','09:00:00','fin',NULL),(107,9,'01:00:00','07:00:00','entre','Dormision'),(108,9,'23:00:00','08:00:00','fin','Dormision'),(111,9,'10:30:00','11:30:00','domingo','pipi'),(112,9,'09:30:00','10:50:00','lunes','Salir a correr'),(113,9,'10:30:00','11:30:00','lunes','pipi'),(114,10,'22:00:00','06:00:00','entre','Dormision'),(115,10,'01:00:00','09:00:00','fin','Dormision'),(117,10,'06:30:00','07:00:00','lunes','Ir al gimnasio'),(118,10,'06:30:00','07:00:00','miercoles','Ir al gimnasio'),(119,10,'06:30:00','07:00:00','jueves','Ir al gimnasio'),(120,10,'09:10:00','09:40:00','domingo','Ir al gimnasio'),(121,10,'09:05:00','10:35:00','sabado','Ir al gimnasio'),(123,10,'09:50:00','10:20:00','domingo','Ir al gimnasio'),(124,11,'03:00:00','10:00:00','entre','Dormision'),(125,11,'03:00:00','10:00:00','fin','Dormision'),(126,12,'01:00:00','13:00:00','entre','Dormision'),(127,12,'01:00:00','13:00:00','fin','Dormision');
/*!40000 ALTER TABLE `horario` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `notes`
--

DROP TABLE IF EXISTS `notes`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `notes` (
  `idnotes` int NOT NULL AUTO_INCREMENT,
  `fecha` date NOT NULL,
  `texto` text NOT NULL,
  `idregistro` int NOT NULL,
  `felicidad` int NOT NULL,
  PRIMARY KEY (`idnotes`),
  KEY `fk_notes_1_idx` (`idregistro`),
  CONSTRAINT `fk_notes_1` FOREIGN KEY (`idregistro`) REFERENCES `registro` (`idregistro`)
) ENGINE=InnoDB AUTO_INCREMENT=6 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `notes`
--

LOCK TABLES `notes` WRITE;
/*!40000 ALTER TABLE `notes` DISABLE KEYS */;
INSERT INTO `notes` VALUES (1,'2025-10-27','y mira dante es un pelotudo y no laburo nada y eso me pone triste wey :\'v',1,10),(2,'2025-11-08','estoy bastante ajustado con los tiempos sinceramente no me veo bien bro ',2,47),(3,'2025-11-10','muy cansado',3,5),(4,'2025-11-11','aura',2,76),(5,'2025-11-11','aura',1,0);
/*!40000 ALTER TABLE `notes` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `objetivo_horario`
--

DROP TABLE IF EXISTS `objetivo_horario`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `objetivo_horario` (
  `idobjetivo_horario` int NOT NULL AUTO_INCREMENT,
  `idusuario_objetivo` int NOT NULL,
  `idhorario` int DEFAULT NULL,
  PRIMARY KEY (`idobjetivo_horario`),
  KEY `fk_objetivo_horario_1_idx` (`idusuario_objetivo`),
  KEY `fk_objetivo_horario_2_idx` (`idhorario`),
  CONSTRAINT `fk_objetivo_horario_1` FOREIGN KEY (`idusuario_objetivo`) REFERENCES `usuario_objetivo` (`idusuario_objetivo`),
  CONSTRAINT `fk_objetivo_horario_2` FOREIGN KEY (`idhorario`) REFERENCES `horario` (`idhorario`)
) ENGINE=InnoDB AUTO_INCREMENT=88 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `objetivo_horario`
--

LOCK TABLES `objetivo_horario` WRITE;
/*!40000 ALTER TABLE `objetivo_horario` DISABLE KEYS */;
INSERT INTO `objetivo_horario` VALUES (80,78,112),(81,79,117),(82,79,118),(83,79,119),(84,79,120),(85,79,121),(87,79,123);
/*!40000 ALTER TABLE `objetivo_horario` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `objetivo_nutricion`
--

DROP TABLE IF EXISTS `objetivo_nutricion`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `objetivo_nutricion` (
  `idobjetivo_nutricion` int NOT NULL AUTO_INCREMENT,
  `obj_proteina` float NOT NULL,
  `obj_grasa` float NOT NULL,
  `obj_carbohidrato` float NOT NULL,
  `idregistro` int NOT NULL,
  PRIMARY KEY (`idobjetivo_nutricion`),
  KEY `fk_objetivo_nutricion_1_idx` (`idregistro`),
  CONSTRAINT `fk_objetivo_nutricion_1` FOREIGN KEY (`idregistro`) REFERENCES `registro` (`idregistro`)
) ENGINE=InnoDB AUTO_INCREMENT=12 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `objetivo_nutricion`
--

LOCK TABLES `objetivo_nutricion` WRITE;
/*!40000 ALTER TABLE `objetivo_nutricion` DISABLE KEYS */;
INSERT INTO `objetivo_nutricion` VALUES (11,176,64,200,10);
/*!40000 ALTER TABLE `objetivo_nutricion` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `objetivos`
--

DROP TABLE IF EXISTS `objetivos`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `objetivos` (
  `idobjetivos` int NOT NULL AUTO_INCREMENT,
  `nombreobjetivo` varchar(45) NOT NULL,
  `idcategoria` int NOT NULL,
  `valor` int NOT NULL,
  PRIMARY KEY (`idobjetivos`),
  KEY `fk_objetivos_1_idx` (`idcategoria`),
  CONSTRAINT `fk_objetivos_1` FOREIGN KEY (`idcategoria`) REFERENCES `categoria` (`idcategoria`)
) ENGINE=InnoDB AUTO_INCREMENT=44 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `objetivos`
--

LOCK TABLES `objetivos` WRITE;
/*!40000 ALTER TABLE `objetivos` DISABLE KEYS */;
INSERT INTO `objetivos` VALUES (1,'Ir al gimnasio',16,10),(11,'definicion',15,10),(12,'volumen',15,10),(26,'Salir a correr',16,8),(27,'Dormir 8 horas diarias',17,10),(28,'Acostarse antes de medianoche',17,6),(29,'Bañarse diariamente',26,4),(30,'Cepillarse los dientes 2 veces al día',26,4),(31,'Chequeo médico anual',19,12),(32,'Practicar meditación diaria',20,8),(33,'Escuchar música relajante',20,5),(34,'Llamar a un amigo o familiar',21,6),(35,'Evitar redes sociales 1 hora antes de dormir',22,10),(36,'Estudiar',23,10),(37,'Entregar tareas a tiempo',23,6),(38,'Cumplir horario laboral',24,10),(39,'Planificar la semana el domingo',25,10),(40,'Ahorrar un porcentaje del sueldo',26,8),(41,'Mantener el cuarto ordenado',27,5),(42,'lolito',28,5);
/*!40000 ALTER TABLE `objetivos` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `registro`
--

DROP TABLE IF EXISTS `registro`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `registro` (
  `idregistro` int NOT NULL AUTO_INCREMENT,
  `username` varchar(45) NOT NULL,
  `password` varchar(45) NOT NULL,
  `estatura` int NOT NULL,
  `peso` double NOT NULL,
  `puntos_salud` int NOT NULL,
  `puntos_responsabilidad` int NOT NULL,
  `puntos_psicologia` int NOT NULL,
  `acceso` int NOT NULL,
  PRIMARY KEY (`idregistro`)
) ENGINE=InnoDB AUTO_INCREMENT=13 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `registro`
--

LOCK TABLES `registro` WRITE;
/*!40000 ALTER TABLE `registro` DISABLE KEYS */;
INSERT INTO `registro` VALUES (1,'cinco','5',190,70,9999,99999,100029,0),(2,'cuatro','4',175,80,1250,1250,1265,0),(3,'tres','3',165,54,750,750,640,0),(5,'dos','2',151,60,300,300,300,0),(7,'pa','pa',170,80,0,0,0,0),(8,'pe','pi',175,80,0,0,0,1),(9,'dan','te',170,70,0,0,0,1),(10,'pan','cho',180,80,12,0,0,1),(11,'wa','za',18,12,0,0,0,1),(12,'zi','zou',70,70,0,0,0,1);
/*!40000 ALTER TABLE `registro` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `registro_comida`
--

DROP TABLE IF EXISTS `registro_comida`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `registro_comida` (
  `idregistro_comida` int NOT NULL AUTO_INCREMENT,
  `idcomidas` int DEFAULT NULL,
  `ing_manual` tinyint NOT NULL,
  `proteina` float NOT NULL,
  `carbohidrato` float NOT NULL,
  `grasa` float NOT NULL,
  `nombre_comida` varchar(45) NOT NULL,
  `idregistro` int NOT NULL,
  `fecha` date NOT NULL,
  PRIMARY KEY (`idregistro_comida`),
  KEY `fk_registro_comida_1_idx` (`idcomidas`),
  KEY `fk_registro_comida_2_idx` (`idregistro`),
  CONSTRAINT `fk_registro_comida_1` FOREIGN KEY (`idcomidas`) REFERENCES `comidas` (`idcomidas`),
  CONSTRAINT `fk_registro_comida_2` FOREIGN KEY (`idregistro`) REFERENCES `registro` (`idregistro`)
) ENGINE=InnoDB AUTO_INCREMENT=10 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `registro_comida`
--

LOCK TABLES `registro_comida` WRITE;
/*!40000 ALTER TABLE `registro_comida` DISABLE KEYS */;
INSERT INTO `registro_comida` VALUES (8,NULL,1,3,5,4,'pepa',10,'2025-11-16'),(9,21,0,4,13.5,1,'Garbanzos cocidos',10,'2025-11-16');
/*!40000 ALTER TABLE `registro_comida` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `rutina`
--

DROP TABLE IF EXISTS `rutina`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `rutina` (
  `idrutina` int NOT NULL AUTO_INCREMENT,
  `idregistro` int NOT NULL,
  `idejercicio` int NOT NULL,
  `series_repeticion` varchar(45) NOT NULL,
  `dia` varchar(45) NOT NULL,
  PRIMARY KEY (`idrutina`),
  KEY `fk_rutina_2_idx` (`idejercicio`),
  KEY `fk_rutina_1_idx` (`idregistro`),
  CONSTRAINT `fk_rutina_1` FOREIGN KEY (`idregistro`) REFERENCES `registro` (`idregistro`),
  CONSTRAINT `fk_rutina_2` FOREIGN KEY (`idejercicio`) REFERENCES `ejercicio` (`idejercicio`)
) ENGINE=InnoDB AUTO_INCREMENT=73 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `rutina`
--

LOCK TABLES `rutina` WRITE;
/*!40000 ALTER TABLE `rutina` DISABLE KEYS */;
INSERT INTO `rutina` VALUES (33,3,2,'3x10','lunes'),(34,3,9,'3x10','lunes'),(35,3,11,'3x10','lunes'),(36,3,17,'3x10','lunes'),(37,3,22,'3x10','lunes'),(38,3,26,'3x10','miercoles'),(39,3,29,'3x10','miercoles'),(40,3,30,'3x10','miercoles'),(41,3,35,'3x10','miercoles'),(42,3,39,'3x10','miercoles'),(43,3,2,'3x10','viernes'),(44,3,9,'3x10','viernes'),(45,3,11,'3x10','viernes'),(46,3,17,'3x10','viernes'),(47,3,22,'3x10','viernes'),(48,10,1,'3x10','lunes'),(49,10,2,'3x10','lunes'),(50,10,3,'3x10','lunes'),(51,10,11,'3x10','lunes'),(52,10,22,'3x10','lunes'),(53,10,9,'3x10','miercoles'),(54,10,8,'3x10','miercoles'),(55,10,16,'3x10','miercoles'),(56,10,19,'3x10','miercoles'),(57,10,42,'3x10','miercoles'),(58,10,26,'3x10','jueves'),(59,10,29,'3x10','jueves'),(60,10,30,'3x10','jueves'),(61,10,35,'3x10','jueves'),(62,10,39,'3x10','jueves'),(63,10,1,'3x10','sabado'),(64,10,2,'3x10','sabado'),(65,10,3,'3x10','sabado'),(66,10,11,'3x10','sabado'),(67,10,22,'3x10','sabado'),(68,10,9,'3x10','domingo'),(69,10,8,'3x10','domingo'),(70,10,16,'3x10','domingo'),(71,10,19,'3x10','domingo'),(72,10,42,'3x10','domingo');
/*!40000 ALTER TABLE `rutina` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `usuario_completacion`
--

DROP TABLE IF EXISTS `usuario_completacion`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `usuario_completacion` (
  `idusuario_completacion` int NOT NULL AUTO_INCREMENT,
  `idobjetivo_horario` int DEFAULT NULL,
  `fecha` date DEFAULT NULL,
  `idusuario_objetivo` int DEFAULT NULL,
  PRIMARY KEY (`idusuario_completacion`),
  KEY `fk_ususario_completacion_1_idx` (`idobjetivo_horario`),
  KEY `fk_usuario_completacion_1p_idx` (`idusuario_objetivo`),
  CONSTRAINT `fk_usuario_completacion_1p` FOREIGN KEY (`idusuario_objetivo`) REFERENCES `usuario_objetivo` (`idusuario_objetivo`) ON DELETE CASCADE ON UPDATE RESTRICT,
  CONSTRAINT `fk_ususario_completacion_1` FOREIGN KEY (`idobjetivo_horario`) REFERENCES `objetivo_horario` (`idobjetivo_horario`) ON DELETE CASCADE ON UPDATE RESTRICT
) ENGINE=InnoDB AUTO_INCREMENT=73 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `usuario_completacion`
--

LOCK TABLES `usuario_completacion` WRITE;
/*!40000 ALTER TABLE `usuario_completacion` DISABLE KEYS */;
INSERT INTO `usuario_completacion` VALUES (62,80,NULL,NULL),(63,81,NULL,NULL),(64,82,NULL,NULL),(65,83,NULL,NULL),(66,84,NULL,NULL),(67,85,NULL,NULL),(69,87,NULL,NULL),(70,NULL,'2025-11-10',80),(72,NULL,NULL,82);
/*!40000 ALTER TABLE `usuario_completacion` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `usuario_objetivo`
--

DROP TABLE IF EXISTS `usuario_objetivo`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `usuario_objetivo` (
  `idusuario_objetivo` int NOT NULL AUTO_INCREMENT,
  `idregistro` int NOT NULL,
  `idobjetivos` int NOT NULL,
  PRIMARY KEY (`idusuario_objetivo`),
  KEY `fk_usuario_objetivo_1_idx` (`idobjetivos`),
  KEY `fk_usuario_objetivo_2_idx` (`idregistro`),
  CONSTRAINT `fk_usuario_objetivo_1` FOREIGN KEY (`idobjetivos`) REFERENCES `objetivos` (`idobjetivos`),
  CONSTRAINT `fk_usuario_objetivo_2` FOREIGN KEY (`idregistro`) REFERENCES `registro` (`idregistro`)
) ENGINE=InnoDB AUTO_INCREMENT=83 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `usuario_objetivo`
--

LOCK TABLES `usuario_objetivo` WRITE;
/*!40000 ALTER TABLE `usuario_objetivo` DISABLE KEYS */;
INSERT INTO `usuario_objetivo` VALUES (77,3,1),(78,9,26),(79,10,1),(80,10,31),(82,10,11);
/*!40000 ALTER TABLE `usuario_objetivo` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Dumping events for database 'proyecto_arbol'
--

--
-- Dumping routines for database 'proyecto_arbol'
--
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- Dump completed on 2025-11-16 13:53:11
