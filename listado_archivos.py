prefijo = "python3 ./instancias/Falkenauer_U/Falkenauer_U"
posfijo = ".txt >> fo_constructivo.log"
dimensiones=('120','250','500','1000')
for d in dimensiones:    
    for n in range(20):
        nombre = prefijo + d + "_"
        if n < 10:
            nombre += "0" + str(n)
        else:
            nombre += str(n)
        nombre += posfijo
        print(nombre)
            
            
    