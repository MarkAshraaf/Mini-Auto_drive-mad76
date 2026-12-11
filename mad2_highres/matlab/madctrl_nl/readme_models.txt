Ursprüngliche Modelle von Herrn Wolfmüller:
--------------------------------------------

das Simulink File  's7_7_p3_d1_DCC_PID_pred.slx'  ist das Simulationsprogramm mit der Ovalschleife und zwar mit vollem funktionalen Umfang. Das Simulink File 's7_7_p3_d1_DCC_PID_pred_ sim.slx' ist nur eine Kopie davon, das sie löschen können.  Beim Starten des Programms wird die InitFcn-Callback-Function 's7_data_work.m' gebraucht. In diesem File wird am Ende auch mein Parameterprogramm 'Kfz_s7_7_oval_par.m' noch ausgeführt. Damit müssten im Workspace alle Parameter für die Simulation vorhanden sein. 

Ich habe noch eine Variante ohne NL-Beobachter mit minimal Funktionalität mit dem Namen  's7_7_p3_d1_DCC_PID_pred_min.slx' zur Verfügung gestellt. Der Code dürfte um 1/3 kürzer und die Laufzeit natürlich ebenfalls kleiner werden.

Im File 's7_7_p3_d1_DCC_PID_pred_sim_code.slx' sind alle Anzeigen gelöscht. Mit diesem File habe ich dann schon Code generiert. Die Schnittstellen müssen sie natürlich noch entsprechend ergänzen.



Problematisch:

Redefinition von CarInputsCmdForward
