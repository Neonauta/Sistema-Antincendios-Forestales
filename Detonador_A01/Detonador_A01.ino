	int clockpin = 2; 	//Indicador de lectura de los bits       SH
	int data     = 1;   //Envio de datos a registros             DS
	int latch    = 0;  	//Indicador de pin de salida en ATtiny85 ST

	const int  aumenta_timmer  = 4 ;  // Aumento de cuenta Timmer (+).
	const int  inicia_timmer 	 = 3;   // Inicio de cuenta descendente.

	//Definición de candado de no activación en tierra.
	int CuentaCandado = 0;
	boolean QuitaCandado = false;
	unsigned long temporizador;
	unsigned long duracion = 180000; //Pasar a 150000 ms para tiempo estimado de preparación de bomba armada, es decir 150000 ms = 2 minutos y 30 segundos.
																	//Tiempo refinado llega a 180000 ms que son 3 minutos.

	//Definición de Contador Ascendente
	int contador             			 		 = 0;
	int contadorU            			 		 = 0;
	int contadorD            			 		 = 0;
	int contadorC            			 		 = 0;
	int contadorM             		 		 = 0;
	int estado_aumenta_timmer      		 = 0;   // estado actual del botón
	int estado_aumenta_timmer_anterior = 1;  // estado anterior del botón

	//Declaración de banderas necesarias para contadores, detonación y set de tiempo.
	boolean start            = false;
	boolean start1           = false;
	boolean ena_D            = false;
	boolean ena_C            = false;
	boolean ok               = false;
	boolean detonado 				 = false;

	unsigned long time;
	float tiempo = 1000;
	unsigned long  t = 0;

	//Definición de variables para Contador Descendente

	int estado_inicia_timmer  = 0;     // estado actual del botón
	int estado_inicia_timmer_anterior = 1;     // estado anterior del botón

	//Array de dígitos para display y activación de salida de detonación en registro.
	//Nota Importante: el display tiene las conexiones al contrario, por ello el pin 8
	//de los registros 74HC595 es el primer dígito.
	const int NUM[] = {
		// Definición de segmentos para display
	  191,   //Numero 0 en binario es : 10111111 NUM[0]
	  134,   //Numero 1 en binario es : 10000110 NUM[1]
	  219,   //Numero 2 en binario es : 11011011 NUM[2]
	  207,   //Numero 3 en binario es : 11001111 NUM[3]
	  230,   //Numero 4 en binario es : 11100110 NUM[4]
	  237,   //Numero 5 en binario es : 11101101 NUM[5]
	  253,   //Numero 6 en binario es : 11111101 NUM[6]
	  135,   //Numero 7 en binario es : 10000111 NUM[7]
	  255,   //Numero 8 en binario es : 11111111 NUM[8]
	  239,   //Numero 9 en binario es : 11101111 NUM[9]
	  191,   //Numero 0 en binario es : 10111111 NUM[10]

		// Definición de dígitos del display.
	  14,    //Dígito 1 en binario es : 00001110 NUM[11]
	  13,    //Dígito 2 en binario es : 00001101 NUM[12]
	  11,    //Dígito 3 en binario es : 00001011 NUM[13]
	  7,     //Numero 0 en binario es : 00000111 NUM[14]

		// Definición de status detonar bomba.
		46,    //Activación Posttiempo 00101110    NUM[15]
		45,		 //Activación Posttiempo 00101101    NUM[16]
		43,		 //Activación Posttiempo 00101011    NUM[17]
		39,		 //Activación Posttiempo 00100111    NUM[18]

		// Definición del saludo del sistema al encenderse.
		118,	 //Letra H en binario								 NUM[19]
		63, 	 //Letra O en binario 							 NUM[20]
		56,		 //Letra L en binario								 NUM[21]
		119,	 // Letra A en binario							 NUM[22]
	};

	void setup() {
	  pinMode(aumenta_timmer, INPUT);
	  pinMode(inicia_timmer, INPUT);

	  pinMode(latch, OUTPUT);
	  pinMode(clockpin, OUTPUT);
	  pinMode(data, OUTPUT);

		temporizador = millis();
	}

	void loop()
	{
		if (start == false && !detonado) {
	    digitalWrite(latch, LOW);
	    shiftOut(data, clockpin, MSBFIRST, NUM[11]); // Paso de valor del número a dígito 1 en el display.
	    shiftOut(data, clockpin, MSBFIRST, NUM[19]);  // lee el arreglo y pasa cada NUM a lectura binaria [H].
	    digitalWrite(latch, HIGH);
	    delayMicroseconds(1);
	    
			digitalWrite(latch, LOW);
	    shiftOut(data, clockpin, MSBFIRST, NUM[12]); // Paso de valor del número a dígito 2 en el display.
	    shiftOut(data, clockpin, MSBFIRST, NUM[20]);  // lee el arreglo y pasa cada NUM a lectura binaria [O].
	    digitalWrite(latch, HIGH);
	    delayMicroseconds(1);

	    digitalWrite(latch, LOW);
	    shiftOut(data, clockpin, MSBFIRST, NUM[13]); // Paso de valor del número a dígito 3 en el display.
	    shiftOut(data, clockpin, MSBFIRST, NUM[21]); // lee el arreglo y pasa cada NUM a lectura binaria [L].
	    digitalWrite(latch, HIGH);
	    delayMicroseconds(1);

	    digitalWrite(latch, LOW);
	    shiftOut(data, clockpin, MSBFIRST, NUM[14]); // Paso de valor del número a dígito 4 en el display.
	    shiftOut(data, clockpin, MSBFIRST, NUM[22]); // lee el arreglo y pasa cada NUM a lectura binaria [A].
	    digitalWrite(latch, HIGH);
	    delayMicroseconds(1);											
		}
	  estado_aumenta_timmer = digitalRead(aumenta_timmer);
	  estado_inicia_timmer = digitalRead(inicia_timmer);

	  if (estado_aumenta_timmer != estado_aumenta_timmer_anterior) {
	    if (estado_aumenta_timmer == HIGH) {
	      start = true;
	      start1 = false;
	      ok = false;

	      if (contador <= 119) { //Lo tenía en 5940. 119 equivalente a 2 minutos pero ingresándolo en base 0.

	        if (contadorU >= 10) {
	          contadorU = 0;
	        }
	        if (contadorU >= 9) {
	          contadorD++;
	        }
	        if (contadorD >= 10) {
	          contadorD = 0;
	          contadorC++;
	        }
	        if (contadorC >= 10) {
	          contadorC = 0;
	          contadorM++;
	        }
	        if (contadorM >= 10) {
	          contadorM = 0;
	        }
	        contador++;
	        contadorU++;
	      }
	    }
	  }
	  estado_aumenta_timmer_anterior  = estado_aumenta_timmer;

	  if (estado_inicia_timmer != estado_inicia_timmer_anterior ) {
	    if (estado_inicia_timmer == HIGH && contador > 0) {
	      start1 = true;   
	      ok = true;
	    }
	  }
	  estado_inicia_timmer_anterior  = estado_inicia_timmer;

	  if (start1 == true) {
	    time = millis();
	    if (time - t > tiempo) {
	      t = time;
	      if (contador > 0) {
	        contador--;
	        contadorU--;

	        if (contadorU == 0) {
	          contadorU = 10;
	        }

	        if (contadorU == 9) {
	          if (contadorD > 0) {
	            contadorD--;
	          }
	        }
	        else if (contadorD == 0 && contadorU == 10) {
	          ena_D = true;
	        }

	        if ((ena_D == true) && (contadorU == 9)) {
	          if (contadorC > 0) {
	            contadorD = 5;
	            ena_D = false;
	            contadorC--;
	          }
	        }
	        if (contadorC == 0 && contadorD == 0 && contadorU == 10) {
	          ena_C = true;
	        }
	        if (ena_C == true && contadorD == 5 && contadorU == 9) {
	          if (contadorM > 0) {
	            contadorC = 9 ;
	            ena_C = false;
	            contadorM--;
	          }
	        }
	      }
	    }
	    //cont ();
			//detona();

			if (millis() - temporizador < duracion){
				QuitaCandado = false;
				detonado = false;
				CuentaCandado++;
				cont();
			}
			else if (millis() - temporizador >= duracion){
				QuitaCandado = true;
			}

			/* if (contador == 0 && !detonado && QuitaCandado == true){
				detona();
				detonado = true;
			}
			else if (contador > 0 && !detonado) {
				cont();}
			*/
	  }		
		
		//if (contadorU == 0 && contadorD == 0 && contadorC == 0 && contadorM == 0) { //contadorU == 10
	    //ok = false;
			//QuitaCandado = false;
			//detonado = false;
	  //}

		if (start == true) {
			if (contador == 0 && !detonado && QuitaCandado == true && estado_inicia_timmer == HIGH) {
				detona();
				detonado = true;
			} else if (contador > 0 && !detonado) {
				cont();
			}
		}

	}

	//Función para "renderizar" visualmente el valor actual del contador en los displays, codificando cada dígito en formato binario compatible 
	//con los segmentos y enviándolo al 74HC595 para su visualización sincronizada.
	void cont() {

		detonado = false;
		QuitaCandado = false;

	  digitalWrite(latch, LOW);
	  if (ok == false && contadorU >= 0 && contadorD >= 0 && contadorC >= 0 && contadorM >= 0) {
	    shiftOut(data, clockpin, MSBFIRST, NUM[11]);
	  }
	  else if (ok == true && (contadorU > 0 || contadorD > 0 || contadorC > 0 || contadorM > 0)) {
	    shiftOut(data, clockpin, MSBFIRST, NUM[11]);
	  }
	  shiftOut(data, clockpin, MSBFIRST, NUM[contadorM]); 
	  digitalWrite(latch, HIGH);
	  delayMicroseconds(1);


	  digitalWrite(latch, LOW);
	  if (ok == false && contadorU >= 0 && contadorD >= 0 && contadorC >= 0 && contadorM >= 0) {
	    shiftOut(data, clockpin, MSBFIRST, NUM[12]); 
	  }
	  else if (ok == true && (contadorU > 0 || contadorD > 0 || contadorC > 0 || contadorM > 0)) {
	    shiftOut(data, clockpin, MSBFIRST, NUM[12]); 
	  }
	  shiftOut(data, clockpin, MSBFIRST, NUM[contadorC]); 
	  digitalWrite(latch, HIGH);
	  delayMicroseconds(1);


	  digitalWrite(latch, LOW);
	  if (ok == false && contadorU >= 0 && contadorD >= 0 && contadorC >= 0 && contadorM >= 0) {
	    shiftOut(data, clockpin, MSBFIRST, NUM[13]); 
	  }
	  else if (ok == true && (contadorU > 0 || contadorD > 0 || contadorC > 0 || contadorM > 0)) {
	    shiftOut(data, clockpin, MSBFIRST, NUM[13]); 
	  }
	  shiftOut(data, clockpin, MSBFIRST, NUM[contadorD]); 
	  digitalWrite(latch, HIGH);
	  delayMicroseconds(1);


	  digitalWrite(latch, LOW);
	  if (ok == false && contadorU >= 0 && contadorD >= 0 && contadorC >= 0 && contadorM >= 0) {
	    shiftOut(data, clockpin, MSBFIRST, NUM[14]);
	  }
	  else if (ok == true && (contadorU > 0 || contadorD > 0 || contadorC > 0 || contadorM > 0)) {
	    shiftOut(data, clockpin, MSBFIRST, NUM[14]);
	  }
	  shiftOut(data, clockpin, MSBFIRST, NUM[contadorU]);
	  digitalWrite(latch, HIGH);
	  delayMicroseconds(1);
	}

	//Función para activar secuencia final de activación del cerillo cuando el contador llega a cero
	//y mantener indefinidamente esa salida en cuanto el tiempo se haya agotado.
	void detona(){
		while(true){
			for(int m = 15 ; m <= 18 ; m++){
				for(int n = 11 ; n <= 14 ; n++){
					digitalWrite(latch, LOW);
					shiftOut(data, clockpin, MSBFIRST, NUM[m]); // Paso de valor del número a dígito m en el display.
					shiftOut(data, clockpin, MSBFIRST, NUM[n]);  // lee el arreglo y pasa cada NUM[n] a lectura binaria.
					digitalWrite(latch, HIGH);
					delayMicroseconds(1);
				}			
			}
		}
	
	 /*
		digitalWrite(latch, LOW);
		shiftOut(data, clockpin, MSBFIRST, NUM[15]);
		shiftOut(data, clockpin, MSBFIRST, NUM[11]);
		digitalWrite(latch, HIGH);
		delayMicroseconds(1);


		digitalWrite(latch, LOW);
		shiftOut(data, clockpin, MSBFIRST, NUM[16]);
		shiftOut(data, clockpin, MSBFIRST, NUM[12]);
		digitalWrite(latch, HIGH);
		delayMicroseconds(1);


		digitalWrite(latch, LOW);
		shiftOut(data, clockpin, MSBFIRST, NUM[17]);
		shiftOut(data, clockpin, MSBFIRST, NUM[13]);
		digitalWrite(latch, HIGH);
		delayMicroseconds(1);


		digitalWrite(latch, LOW);
		shiftOut(data, clockpin, MSBFIRST, NUM[18]);
		shiftOut(data, clockpin, MSBFIRST, NUM[14]);
		digitalWrite(latch, HIGH);
		delayMicroseconds(1); 												*/
	}