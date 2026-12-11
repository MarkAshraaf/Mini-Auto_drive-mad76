#!/bin/bash

# Sucht nach den Benutzern in benutzer
# a) Ist der benutzer da, wird das Home Verzeichnis gelöscht
# b) Geprüft, ob es gelöscht wurde. Falls nicht Abbruch und weiter mit dem nächsten Nutzer
# c) Dann pwd auf default PW setzen
# d) Neues Home Verzeichnis anlegen, bezüglich umask gibt es dann zwei mögliche Vorgehensweisen
#     - /etc/skel/.profile modifizieren oder
#     - mit sed in .profile umask string suchen und ersetzen
# e) gnome Settings: Kein Hintergrundbild
# Mit sudo ausführen wegen: mkhomedir_helper, chpasswd, ....

# Liste der Benutzernamen, die zurückgesetzt werden sollen
#benutzer=("lab01" "lab02" "lab03" "lab04" "lab05" "lab06" "lab07" "lab08")
benutzer=("lab01")

# Strings
# Default pwd
DEF_PWD="rtrules"
# Suche und ersetzen
UMA_FND="#umask 022"
UMA_REP="umask 077"


# Schleife über die Benutzernamen im Array benutzer
#  Alle Elemente des Arrays: ${benutzer[@]}
for benutzername in "${benutzer[@]}"; do
    echo "Versuche Reset des Benutzers: $benutzername"
	# Überprüfen mit if auf id, ob der Benutzer existiert.
	#   Anmerkung:  a) /dev/null 2>&1 unterdrückt die Ausgabe, umleitung von stdout stderr nach dev 0
	#               b) if liefert einen exitstatus von 0 zurück, wenn erfolgreich vergl. exit(0) in C
    if id $benutzername > /dev/null 2>&1; then
        echo "> $benutzername : gefunden !"

        # Pfad des Home Verzeichnisses
		home_dir="/home/$benutzername"

		# Home-Verzeichnis des Benutzers löschen
        # Existiert das Home Verzeichnis?
		#  [ ] kurz für test und -d existiert das Verzeichnis
		if [ -d "$home_dir" ]; then
            echo "> $benutzername : lösche Homedir.  $home_dir"
			# Lösche Home Verzeichnis
			rm -rf "$home_dir"
			# Verzeichnis gelöscht (wollte kein if auf rm) ?
			if [ -d "$home_dir" ]; then
				echo "> $benutzername : Fehler beim Löschen von $home_dir - Abbruch Reset $benutzername !"
				continue
			else
			    echo "> $benutzername : $home_dir erfolgreich gelöscht !"
			fi
        else
            echo "> $benutzername : kein Homeverzeichnis"
        fi
		# Passwort zurücksetzen
		# echo wird umgeleitet in den Befehl chpasswd
		#  a) Nicht auf Debian/Ubuntu verfügbar: passwd --stdin
		#  b) auch möglich: echo -e "$DEF_PWD\n$DEF_PWD" | passwd $benutzername
		echo "> $benutzername : Passwort zurücksetzen!"
		echo "$benutzername:$DEF_PWD" | chpasswd

		# Default Homeverzeichnis anlegen
		# a) Das entspricht der Kopie in /etc/skel : https://geek-university.com/das-verzeichnis-etc-skel/
		# b) in /etc/skel/.profile eventuell umask 077
		echo "> $benutzername : Erstelle neues Homedir.  $home_dir"
		mkhomedir_helper "$benutzername"

		# Suche in .profile #umask 022 und ersetze es durch umask 077 / Problem wegen sudo ?
		# a) -i in Deatei ersetzen
		# b) nicht verwendet: \b Wortgrenze suche nach exakten String
		echo "> $benutzername : Setze $UMA_REP"
		sed -i "s/$UMA_FND/$UMA_REP/" "${home_dir}/.profile"

        # Geht nicht ohne X: Kein Hintergrundbild aus führen im Kontext von $benutzername   ??? sudo -u BENUTZERNAME BEFEHL
		#su "$benutzername" -c "gsettings set org.gnome.desktop.background picture-options 'none'"
		#sudo -u $benutzername "gsettings set org.gnome.desktop.background picture-options 'none'"
    else
        echo "> $benutzername : nicht gefunden !"
    fi
done
