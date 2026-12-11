function direction = mbcCheckInitDirectionr(Startpose,Endpose)
    if Startpose(2) > 30 && Endpose(2) > 30
        if Startpose(1) > Endpose(1)
            direction = 1;
        else
            direction = -1;
        end
    elseif Startpose(2) < 30 && Endpose(2) < 30
        if Startpose(1) > Endpose(1)
            direction = -1;
        else
            direction = 1;
        end
    elseif (Startpose(2) < 30 && Endpose(2) > 30) || (Startpose(2) > 30 && Endpose(2) < 30) 
        direction = 1;
    else
        direction = 1;
    end

end