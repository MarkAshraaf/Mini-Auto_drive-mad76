%**************************************************************************
%* create_matfkt('fname', symvar_1, symvar_2,...,symvar_n)                *
%*--------------------------------------------------------                *
%* Übergabeparameter:                                                     *
%*  <fname>       File-Name String                                        *
%*  <symvar_1>    1-te symbolische Funktion                               *
%*  <symvar_2>    2-te symbolische Funktion                               *
%*                   ...                                                  *
%*  <symvar_n>    n-te symbolische Funktion                               *
%*-------------------------------------------------------                 *
%*  Funktion:                                                             *
%*  Generierung einer MATLAB-Function zur Realisierung des Matlab Codes   *
%*  in einem Simulink - MATLAB Function Block                             *
%*                                                      (C) K. Wolfmüller *
%**************************************************************************

function create_matfkt(varargin)

if isstr(varargin{1})
    fname = varargin{1};
    fprintf('Create Matlab-function:\nMATLAB-File-name:   %s.m\n',fname);
else
    fprintf('1.Argument kein Filename !!! ---> ENDE\n')
    return
end


%%
% MATLAB-File: Inhalte erstellen
%-------------------------------
% File-String aus Übergabevariablen erzeugen
Speicher = [];
filestr = '';
a_funk ='';
for ii=1:nargin-1
   uxstr=char(varargin{ii+1});          % String aus sym-Variable u erzeugen
   kk=0;
   % 'matrix()' eliminieren
   k = strfind(uxstr, 'matrix('); 
   work_str='';
   if k > 0
       matsize=size(varargin{ii+1});
       index_ende=length(uxstr)-length('matrix(')-1;
       for i=1:index_ende
           work_str(i)=uxstr(i+k+length('matrix(')-1);
           index=i+k+length('matrix(')-1;
           if i<(index_ende-length('], [')) 
               Klammerstr=uxstr(index:(index+length('], [')-1));
           end
           if ((matsize(1)>1) && (matsize(2)==1))  
               if work_str(i) == ','
                   work_str(i) = ';';  
               end
           else
               if strcmp(Klammerstr,'], [')
                   kk=kk+1;
                   Speicher(kk)=i+1;  % Zeilenumbruchspeicher
               end              
           end                  
       end
   else
       for i=1:length(uxstr)
           work_str(i)=uxstr(i);
       end        
   end
   if kk>0
       kk;
       for i=1:kk
           work_str(Speicher(i)) = ';';
       end
   end
   uxstr=work_str;

   % File String erzeugen
   uxstr=strcat(inputname(ii+1),'=', work_str);
   filestr = strcat(filestr, '\n', uxstr,';');
   a_funk=strcat(a_funk, inputname(ii+1));
   if ii < (nargin-1)
       filestr = strcat(filestr, '\n');
       a_funk=strcat(a_funk, ',');        % Ausgänge String erzeugen
   end    
end        
a_funk=strcat('function [', a_funk, ']=');
a_funk;    
filestr;    
    
% Eingangsliste aus allen Variablen generieren
%-----------------------------------------------------------------
for ii=1:nargin-1
    liste{ii} = symvar(varargin{ii+1});
end

for ii=2:nargin-1
   findflg=false;
   for i=1:length(liste{ii})
       for j=1:length(liste{1})
           findflg=false;
           if liste{ii}(i) == liste{1}(j)
               findflg=true;
               break;
           end   
       end
       if findflg == false
           liste{1}(length(liste{1})+1)=liste{ii}(i);
       end
   end
end


% symbolische Eingangsliste
liste_in(1,:)=liste{1}(:);
liste_in = sort(liste_in);
% String Eingangsliste
liste_instr='';
for ii=1:length(liste_in)-1
    liste_instr=strcat(liste_instr, char(liste_in(ii)), ','); 
end
liste_instr=strcat(liste_instr, char(liste_in(length(liste_in)))); 
e_funk=strcat('(', liste_instr, ')');


% Funktionszeilen-String
work_str = strcat(a_funk, fname, e_funk);
filestr = strcat(work_str, '\n', filestr);


%%
% MATLAB-function.m - File erzeugen
%----------------------------------

%----------------------------------
% File-Formatierung auf 80 Zeichen/Zeile
k=0;
z=0;
formfilestr='';
for i=1:length(filestr)
    k=k+1;
    if (filestr(i)=='\')
        k=0;
    end
    if (k>77) && ((filestr(i)=='+') || (filestr(i)=='-') || (filestr(i)=='*') || (filestr(i)=='/'))
        formfilestr=strcat(formfilestr, filestr(i), '...\n');
        k=0;
        z=z+1;
    else
        formfilestr=strcat(formfilestr, filestr(i));
    end  
end
% File öffnen
%------------
fileID = fopen(strcat(fname,'.m'),'w');
fseek(fileID, 0, 'eof');
fprintf(fileID, formfilestr);
fclose(fileID);
edit(strcat(fname, '.m'));      % MATLAB-File mit Editor öffnen
end

%============  E N D E  ===================================================