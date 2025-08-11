// librerias
#include <gtk/gtk.h> // libreria necesaria para la interfaz grafica
#include <stdbool.h> // libreria enfocada en el manejo de eventos de forma TRUE o FALSE
#include <stdio.h> // libreria para la entrada y salida, necesitamos imprimir por consola
#include <string.h> // multiples funciones como strcmp o strlen nos sirven para las validaciones
#include <stdlib.h> // libreria necesaria para funciones como el system
#include <ctype.h> // libreria que nos permitira transformar la informacion ingresada en tipos de datos numericos
#include <time.h> // libreria obligatoria para la generacion de la factura y generar tasas diarias

// constantes
#define PRODMAX 2000 // cantidad maxima de productos a almacenar en nuestro hipermercado
#define EMPMAX 2000 // cantidad maxima de empleados a almacenar en nuestro hipermercado
#define CLIEMAX 2000 // cantidad maxima de clientes a almacenar en nuestro hipermercado
#define VENMAX 4000 // constante de facturas es igual a la constante de ventas
#define CANTMAX 5000 // maximo de productos a realizar en una compra
#define CAJAS 5 // maximo de cajas
#define DOLAR 4
#define EURO 3.2
#define PESO 1.3
#define IVA 0.16

// structs

typedef struct PRODUCTO{
    int codigo;
    char descripcion [60];
    int cantidad;
    float precio;
    float dolar;
    float euro;
    float peso;
    int compras;
    int dia;
}PROD;

typedef struct EMPLEADO{
    int codigo;
    char nombre [50];
    char apellido[60];
    long int cedula;
    int numeral;
    long int telefono;
    char direccion[80];
    char cargo[30];
}EMP;

typedef struct CLIENTE{
    int codigo;
    char nombre [50];
    char apellido[60];
    int numeral;
    long int telefono;
    char direccion[80];
    long int cedula;
    int ventas;
    // campo identificativo: cedula
}CLI;

typedef struct CAJA{
    int numero_c; // numero caja
    char nombre [50];
    char apellido [60];
    char n_encargado [50];
    char a_encargado [60];
}CA;

//PVENTA = PRODUCTOS VENTA
typedef struct PVENTA{
    int codigo;
    char nombre[50];
    int cantidad;
    float precio_u;
    float bolivares;
    float dolares;
    float euros;
    float pesos;
}PV;

typedef struct VENTA{
    int codigo;
    long int cedula;
    char nombre [50];
    char apellido [60];
    int caja;
    int cantidad;
    PV productos [PRODMAX];
    int dia, mes, semana;
}VE;

typedef struct FACTURA{
    int codigo_r;
    int codigo_v;
    char nombre [50];
    char apellido [60];
    long int cedula;
    // codigo r es el real, a partir de el controlaremos que se eliminen y el
    // codigo_v sera el visible para la eliminacion
    int caja;
    int cantidad;// como estan ligadas venta y factura me voy a encargar que la cantidad sea la misma
    // y asi accedo al contenido en el vector productos venta
    PV contenido[PRODMAX];
    char fecha[20];
    char hora [10];
    float subtotal;
    float iva;
    float total;
    float dolar, euro, peso;
    // todos ellos van a ser los totales,luego de aplicarles IVA
}FA;

// variables globales
int cont_prod = 0;
int *cont = &cont_prod;

int cont_emp = 0;
int *cont_e = &cont_emp;

int cont_cli = 0;
int *cont_c = &cont_cli;

int cont_caja = 0;
int *cajas = &cont_caja;

int cont_venta = 0;
int *ventas = &cont_venta;

int tasa = 0;
int *diario = &tasa;

int fac = 0;
int *cont_f = &fac;

PROD vector_prod [PRODMAX];
PROD vector_aux [PRODMAX];
EMP vector_emp [EMPMAX];
CLI vector_cli [CLIEMAX];
CA vector_caja [CAJAS];
VE vector_venta [VENMAX];
FA vector_fac [VENMAX];

bool esnumero;
bool nombrecorrecto;
bool hayproductos;
bool hayempleados;
bool hayclientes;
bool haycaja;
bool hayfactura;
bool empleados;
bool clientes;
bool caja;
bool modificacion;
bool nuevacaja;
bool numcaja = false;
bool cierre = true;
bool hayventa;
int codigo_mod;
long int cedula_cli;
int codigo_v;
int caja_compra;


// esto es exclusivo para modificaciones
char temp_nombre [60];
int temp_cant;
float temp_precio;
char temp_direccion [80];
long int temp_tel;

// mantener los notebooks abiertos una sola vez
gboolean nt [30];
// nt = cant notebooks

// procedimientos
void Cierre (void);
void Inicializacion(GtkWidget** ventana,PangoFontDescription** fuente,int dim,GtkWidget** notebook);
void IngresarMenu (GtkButton *boton, gpointer data);
void LogicaPrincipal (GtkNotebook *notebook,PangoFontDescription *fuente);
void MenuProducto (GtkButton *boton, gpointer data);
void Productos(GtkNotebook *notebook,PangoFontDescription *fuente);
void AgregarProducto(GtkButton* boton, gpointer data);
void AgregarProducto2(GtkNotebook *notebook,PangoFontDescription *fuente);
void EntradaNumerica(GtkWidget *boton, gpointer data);
void EntradaNombre(GtkWidget *boton, gpointer data);
void EntradaNumerica(GtkWidget *boton, gpointer data);
void EntradaPrecio(GtkWidget *boton, gpointer data);
void EliminarProducto(GtkButton* boton, gpointer data);
void EliminarProducto2(GtkNotebook *notebook,PangoFontDescription*fuente);
void Eliminacion(GtkWidget *button, gpointer data);
void ConsultarProducto(GtkButton* boton, gpointer data);
void ConsultarProducto2(GtkNotebook *notebook,PangoFontDescription*fuente);
void RegistroProducto(GtkWidget *boton);
void ModificarProducto(GtkButton* boton, gpointer data);
void ModificarProducto2(GtkNotebook *notebook,PangoFontDescription*fuente);
void Limpieza(GtkWidget *widget, gpointer data);
void ComprobarProductos(const char * texto);
void Empleados(GtkNotebook *notebook,PangoFontDescription *fuente);
void MenuEmpleado(GtkButton *boton, gpointer data);
void MenuVentas(GtkButton *boton, gpointer data);
void Ventas(GtkNotebook *notebook,PangoFontDescription *fuente);
void MenuFacturas(GtkButton *boton, gpointer data);
void Facturas(GtkNotebook *notebook,PangoFontDescription *fuente);
void Clientes(GtkNotebook *notebook,PangoFontDescription *fuente);
void MenuClientes(GtkButton *boton, gpointer data);
void Cajas(GtkNotebook *notebook,PangoFontDescription *fuente);
void MenuCajas(GtkButton *boton, gpointer data);
void MensajeError (GtkWidget *boton, const char *msj);
void MensajeExito (GtkWidget *boton, const char *msj);
void AgregarEmpleado2(GtkNotebook *notebook,PangoFontDescription *fuente);
void AgregarEmpleado(GtkButton* boton, gpointer data);
void ComprobarNombre(GtkButton *boton, gpointer data);
void ConsultarEmpleado2(GtkNotebook *notebook,PangoFontDescription *fuente);

// funciones
int EstablecerFuente(int tam);
bool ComprobarDigito (char *texto, int n);
bool CodigoExistente(int codigo);
bool HayDigito (const char *texto, int longitud);
bool LeerFichero(const char *nombre, int *ptr);
bool ficheroStruct(const char *nombre, PROD vector[]);
bool FicheroCliente(const char *nombre, CLI vector[]);
bool ComprobarEspacio (const char *nombre, int longitud);
bool FicheroEmpleado(const char * nombre,EMP vector []);
bool FicheroCaja(const char *nombre, CA vector[]);
bool ExtraerDiaFichero (const char *nombre,int *ptr);


GtkWidget *ventana = NULL;
GtkWidget *aux;

int main (int argc, char *argv[]){
    GtkWidget *notebook = NULL;
    PangoFontDescription *fuente = NULL;
    gtk_init (&argc, &argv);
    bool abrirficheros = true;
    int dim = EstablecerFuente(0);

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    int dia = tm.tm_mday;

    Notebooks(nt);
    abrirficheros = LeerFichero("cont_prod.txt",cont);
    if (*cont != 0){
        printf ("PRODUCTOS REGISTRADOS: %d\n",*cont);
        hayproductos = true;
        abrirficheros = ficheroStruct("productos.txt",vector_prod);
        abrirficheros = ExtraerDiaFichero("dias.txt",diario);
        // esta logica es para actualizar la tasa diaria
        if (*diario != dia){
            ActualizarTasa(vector_prod,*cont);
            ActualizarProductos("productos.txt",vector_prod);
        }
    }

    if (abrirficheros){
        abrirficheros = LeerFichero("cont_cli.txt",cont_c);
        if (*cont_c != 0){
            printf ("CLIENTES REGISTRADOS: %d\n",*cont_c);
            hayclientes = true;
            abrirficheros = FicheroCliente("clientes.txt",vector_cli);
        }
    }

    if (abrirficheros){
        abrirficheros = LeerFichero ("cont_emp.txt",cont_e);
        if (*cont_e != 0){
            printf ("EMPLEADOS REGISTRADOS: %d\n",*cont_e);
            abrirficheros = FicheroEmpleado("empleados.txt",vector_emp);
            hayempleados = true;
        }
    }

    if (abrirficheros){
        abrirficheros = LeerFichero("cont_caja.txt",cajas);
        if (*cajas != 0){
            printf ("CAJAS REGISTRADAS: %d\n",*cajas);
            abrirficheros = FicheroCaja("cajas.txt",vector_caja);
            haycaja = true;
        }
    }

    if (abrirficheros){
        abrirficheros = LeerFichero("cont_ventas.txt",ventas);
        if (*ventas != 0){
            printf ("VENTAS REGISTRADAS: %d\n",*ventas);
            CargarVentas("ventas.dat",vector_venta,*ventas);
            hayventa = true;
        }
    }

    if (abrirficheros){
        abrirficheros = LeerFichero("cont_fac.txt",cont_f);
        if (*cont_f != 0){
            printf ("FACTURAS REGISTRADAS: %d\n",*cont_f);
            CargarFacturas("facturas.dat",vector_fac,*cont_f);
            hayfactura = true;
        }
    }

    if (abrirficheros){
        Inicializacion(&ventana,&fuente,dim,&notebook);
        printf ("PROGRAMA INICIADO\n");
        gtk_main ();
        Cierre();
    }

    pango_font_description_free(fuente);
    AlmacenarDia("dias.txt",dia);

    return 0;
}

void Notebooks(gboolean nt []){
    for (int i = 0; i< 30;i++){
        if (nt[i] == false)
            nt[i] = true;
        else
            continue;
    }
}

void ActualizarTasa(PROD vec [],int dim){
    srand(time(NULL));
    int num;
    for (int i = 0; i < dim;i++){
        do{
            num = rand () % 31 - 15;
            vec[i].precio += num;
        }while (vec[i].precio <= 0);

        do{
            num = rand () % 31 - 15;
            vec[i].dolar += num;
        }while (vec[i].dolar <= 0);

        do{
            num = rand() % 31 - 15;
            vec[i].euro += num;
        }while (vec[i].euro <= 0);

        do{
            num = rand () % 31 - 15;
            vec[i].peso += num;
        }while (vec[i].peso <= 0);
    }
}


void AlmacenarDia(const char *nombre, int dia){
    FILE *archivo = fopen (nombre,"w");
    if (archivo == NULL)
        printf ("no se pudo abrir el archivo\n");
    else{
        fprintf(archivo,"%d",dia);
        fclose(archivo);
    }
}

bool ExtraerDiaFichero (const char *nombre,int *ptr){
    FILE *archivo = fopen (nombre,"r");
    bool comp;
    if (archivo == NULL){
        printf ("no se pudo abrir el fichero\n");
        comp = false;
    }
    else{
        fscanf (archivo,"%d",ptr);
        fclose (archivo);
        comp = true;
    }
    return comp;
}

void CargarVentas(const char *nombre, VE *ventas, int num) {
    FILE *archivo = fopen(nombre, "rb");
    if (archivo == NULL) {
        printf ("no se pudo abrir el fichero\n");
    }
    else{
        num = 0;
        while (fread(&ventas[num], sizeof(VE), 1, archivo) == 1) {
            num++;
        }
        fclose(archivo);
    }
}

void CargarFacturas(const char * nombre,FA *facturas,int num){
    FILE *archivo = fopen(nombre,"rb");
    if (archivo == NULL)
        printf ("no se pudo abrir el fichero\n");
    else{
        num = 0;
        while (fread(&facturas[num], sizeof(FA), 1, archivo) == 1) {
            num++;
        }
        fclose(archivo);
    }
}

bool FicheroCaja(const char *nombre, CA vector[]){
	FILE *guardar;
	char linea[500];
	guardar = fopen(nombre, "r");
	bool comp = true;

	if(guardar== NULL){
		printf ("no se pudo abrir el fichero\n");
		comp = false;
	}
	else{
		int i = 0;
		while (fgets(linea, sizeof(linea), guardar) != NULL){
		    if (sscanf(linea,"Caja %d Cajero %s %s Encargado %s %s\n",&vector[i].numero_c,vector[i].nombre,
                 vector[i].apellido,vector[i].n_encargado,vector[i].a_encargado) == 5){
                    i++;
                 }
		}
	}
	fclose(guardar);

	return comp;
}

bool FicheroEmpleado(const char * nombre,EMP vector []){
	FILE *guardar;
	char linea[500];
	guardar = fopen(nombre, "r");

	bool comp = true;
	if(guardar== NULL){
		printf ("no se pudo abrir el fichero\n");
		comp = false;
	}
	else{
		int i=0;
		while (fgets(linea, sizeof(linea), guardar) != NULL){
			if(sscanf(linea,"Codigo %d Nombre %s Apellido %s Cedula %ld Numero Telefonico 0%d-%ld Direccion %s Cargo %s\n",
             &vector[i].codigo,vector[i].nombre,vector[i].apellido,&vector[i].cedula,&vector[i].numeral,
             &vector[i].telefono,vector[i].direccion,vector[i].cargo) == 8){
				i++;
			}
		}
	}
	fclose(guardar);

	return comp;
}

bool FicheroCliente(const char *nombre, CLI vector[]){
	FILE *guardar;
	char linea[500];
	guardar = fopen(nombre, "r");

	bool comp = true;
	if(guardar== NULL){
		printf ("no se pudo abrir el fichero\n");
		comp = false;
	}
	else{
		int i=0;
		while (fgets(linea, sizeof(linea), guardar) != NULL){
			if(sscanf(linea,"Codigo %d Nombre %s Apellido %s Cedula %ld Direccion %s Numero Telefonico 0%d-%ld Compras %d\n",
             &vector[i].codigo,vector[i].nombre,vector[i].apellido,&vector[i].cedula,vector[i].direccion,
             &vector[i].numeral,&vector[i].telefono,&vector[i].ventas) == 8){
				i++;
			}

		}
	}
	fclose(guardar);

	return comp;
}

bool ficheroStruct(const char *nombre, PROD producto[]){
	FILE *guardar;
	char linea[700];
	guardar = fopen(nombre, "r");
	bool comp = true;
	if(guardar== NULL){
		printf ("no se pudo abrir\n");
		comp = false;
	}
	else{
        int i = 0;
		while (fgets(linea, sizeof(linea), guardar) != NULL){ //pasa linea por linea hasta que se termine el fichero
			if(sscanf(linea,"Codigo %d Nombre %s Cantidad %d Precio %f Dolares: %f Euro: %f Peso %f Dia %d Compras %d\n",
             &producto[i].codigo,producto[i].descripcion,&producto[i].cantidad,&producto[i].precio,
             &producto[i].dolar,&producto[i].euro,&producto[i].peso,&producto[i].dia,&producto[i].compras)==9){
                i++;
             }
		}
	}
	fclose(guardar);
	return comp;
}

void GuardarClientes(const char *nombre,CLI vector []){
    FILE *almacenar = fopen(nombre, "a");

	if (almacenar == NULL) {
        printf("No se pudo abrir el archivo para guardar los clientes.\n");
        gtk_main_quit();
    }
    else{
        fprintf(almacenar, "Codigo %d Nombre %s Apellido %s Cedula %ld Direccion %s Numero Telefonico 0%d-%ld Compras %d\n",
                vector[*cont_c].codigo,vector[*cont_c].nombre,vector[*cont_c].apellido,
                vector[*cont_c].cedula,vector[*cont_c].direccion,vector[*cont_c].numeral,vector[*cont_c].telefono,
                vector[*cont_c].ventas);
    }


    fclose(almacenar);
}

void GuardarEmpleados (const char *nombre,EMP vector []){
    FILE *almacenar = fopen(nombre, "a");

	if (almacenar == NULL) {
        printf("No se pudo abrir el archivo para guardar los empleados.\n");
        gtk_main_quit();
    }
    else{
        fprintf(almacenar,"Codigo %d Nombre %s Apellido %s Cedula %ld Numero Telefonico 0%d-%ld Direccion %s Cargo %s\n",
                vector[*cont_e].codigo,vector[*cont_e].nombre,vector[*cont_e].apellido,vector[*cont_e].cedula,
                vector[*cont_e].numeral,vector[*cont_e].telefono,vector[*cont_e].direccion,vector[*cont_e].cargo);
    }
    fclose(almacenar);
}

void guardarProductos(const char *nombre, PROD vector[]) {
    FILE *pro = fopen(nombre, "a");

	if (pro == NULL) {
        printf("No se pudo abrir el archivo para guardar los productos.\n");
        gtk_main_quit();
    }
    else
        fprintf(pro, "Codigo %d Nombre %s Cantidad %d Precio %.2f Dolares: %.2f Euro: %.2f Peso %.2f Dia %d Compras %d \n",vector[*cont].codigo,
                vector[*cont].descripcion,vector[*cont].cantidad,vector[*cont].precio,
                vector[*cont].dolar,vector[*cont].euro,vector[*cont].peso,vector[*cont].dia,
                vector[*cont].compras);
    fclose(pro);
}

void ActualizarEmpleados(const char *nombre,EMP vector []){
    FILE* sobrescribir = fopen (nombre,"w");

    if (sobrescribir == NULL){
        printf ("ERROR FATAL AL SOBRESCRIBIR LOS DATOS DEL FICHERO\n");
        gtk_main_quit();
    }
    else{
        for (int i = 0; i<*cont_e;i++){
            fprintf(sobrescribir,"Codigo %d Nombre %s Apellido %s Cedula %ld Numero Telefonico 0%d-%ld Direccion %s Cargo %s\n",
                vector[i].codigo,vector[i].nombre,vector[i].apellido,vector[i].cedula,
                vector[i].numeral,vector[i].telefono,vector[i].direccion,vector[i].cargo);
        }
    }
    fclose(sobrescribir);
}

void AlterarGlobal (const char *nombre, int *ptr){
    FILE *escribir = fopen (nombre,"w");

    if (escribir == NULL){
        printf ("ERROR FATAL, no se pudo sobrescribir el fichero\n");
        gtk_main_quit();
    }
    else{
        fprintf (escribir,"%d",*ptr);
    }
    fclose (escribir);
}

bool LeerFichero(const char *nombre, int *ptr){
    FILE *leer = fopen(nombre,"r");
    bool comp;
    if (leer == NULL){
        printf ("no se pudo abrir el fichero\n");
        comp = false;
    }
    else{
        fscanf (leer,"%d",ptr);
        comp = true;
    }
    fclose (leer);
    return comp;
}

int EstablecerFuente(int tam){
    // esta funcion nos permite ajustar la dimension de las fuentes dependiendo si quiero
    // mostrar un texto grande o chiquito, tam indica que tan grande o chiquito sera
    switch (tam){
        case 0:
            tam = 72;
        break;

        case 1:
            tam = 48;
        break;

        case 2:
            tam = 24;
        break;

        case 3:
            tam = 16;
        break;

    }
    return (tam);
}

bool ComprobarDigito (char *texto , int n){
    bool esdigito = true;
    int longitud = strlen(texto);
    int cont=0;

    for (int i = 0;i < longitud;i++){
        if (i == 0){
            if (texto[0] == '-'){
                esdigito = false;
                break;
            }
        }
        if (texto[i] == ','){
            texto[i] = '.';
        }
        if (isspace(texto[i])){
        	esdigito = false;
        	break;
		}
        // esta validacion nos permite que al ingresarse un monto con decimal como el precio
        // nos genere datos adecuados
        if (texto[i] == '.'){
            if(n==1){ //si n ==1 es porque se envio un entero
                esdigito = false;
                break;
            }
            else{
                cont++;
                if(cont > 1){
                    esdigito = false;
                    break;
                }
                continue;
            }
        }

        else{
            if (!isdigit(texto[i])){
                esdigito =false;
                break;
            }
        }
    }
    return (esdigito);
}


void EntradaPrecio(GtkWidget *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

        if (strlen(texto) == 0 || texto == NULL){
            MensajeError(boton,"EL PRODUCTO NO PUEDE TENER PRECIO NULO");
            nombrecorrecto = false;
        }
        else{
            esnumero = ComprobarDigito(texto,0);//se envia 0 para indicar que valida un flotante
            if (esnumero == false){
                MensajeError(boton,"EL PRODUCTO NO PUEDE TENER PRECIOS INCORRECTOS");
                nombrecorrecto = false;
            }
            else{
                float precio = atof(texto);
                if (precio <= 5){
                    MensajeError(boton,"PRECIO INCORRECTO");
                    nombrecorrecto = false;
                }
                else{
                    vector_prod[*cont].precio = precio;
                }
            }
        }
}

void EntradaCantidad(GtkWidget *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

        if (strlen(texto) == 0 || texto == NULL){
            MensajeError(boton,"EL PRODUCTO NO PUEDE TENER CANTIDADES NULAS");
            nombrecorrecto = false;
        }
        else{
            esnumero = ComprobarDigito(texto,1);//se envia 1 para indicar que se valida un entero
            if (esnumero == false){
                MensajeError(boton,"VALORES DE CANTIDAD INCORRECTOS");
                nombrecorrecto = false;
            }
            else{
                int cant = atoi(texto);
                if (cant == 0){
                    MensajeError(boton,"EL PRODUCTO NO PUEDE TENER VALOR CERO");
                    nombrecorrecto = false;
                }
                else{
                    vector_prod[*cont].cantidad = cant;
                }
            }
        }
}

void ComprobarProductos(const char * texto){
    nombrecorrecto = true;
    if (*cont != 0){
        for (int i = 0; i < *cont; i++){
            if (strcmp (vector_prod[i].descripcion,texto) == 0){
                nombrecorrecto = false;
                break;
            }
        }

        for (int i = 0; i < strlen(texto);i++){
            if (isspace(texto[i])){
                nombrecorrecto = false;
                break;
            }
        }

    }
}

void MensajeError (GtkWidget *boton, const char *msj){
    GtkWidget *vent = gtk_widget_get_toplevel(boton);
    GtkWidget *dialog;

    dialog = gtk_message_dialog_new(GTK_WINDOW(vent),
                                    GTK_DIALOG_DESTROY_WITH_PARENT,
                                    GTK_MESSAGE_ERROR,
                                    GTK_BUTTONS_CLOSE,
                                    "%s",msj);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

void MensajeExito (GtkWidget *boton, const char *msj){
    GtkWidget *vent = gtk_widget_get_toplevel(boton);
    GtkWidget *dialog;

    dialog = gtk_message_dialog_new(GTK_WINDOW(vent),
                                    GTK_DIALOG_DESTROY_WITH_PARENT,
                                    GTK_MESSAGE_INFO,
                                    GTK_BUTTONS_CLOSE,
                                    "%s",msj);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}


void EntradaNombre(GtkWidget *boton, gpointer data){
    char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    ComprobarProductos(texto);
    if (!nombrecorrecto)
        MensajeError(boton,"EL PRODUCTO YA EXISTE O CONTIENE ESPACIOS EN BLANCO");
    else{
        if (strlen(texto) == 0 || strlen(texto) >= 50){
            MensajeError(boton,"EL PRODUCTO NO PUEDE TENER UN NOMBRE NULO");
            nombrecorrecto = false;
        }
        else
            strcpy(vector_prod[*cont].descripcion,texto);
    }
}

void RegistroProducto(GtkWidget *boton){
    if (nombrecorrecto == true){
        hayproductos = true;
        time_t t = time(NULL);
        struct tm tm = *localtime(&t);
        int dia = tm.tm_mday;

        vector_prod[*cont].codigo = *cont + 1;
        vector_prod[*cont].dia = dia;
        vector_prod[*cont].dolar = (vector_prod[*cont].precio / DOLAR);
        vector_prod[*cont].euro = (vector_prod[*cont].precio / EURO);
        vector_prod[*cont].peso = (vector_prod [*cont].precio / PESO);
        vector_prod[*cont].compras = 0;

        guardarProductos("productos.txt",vector_prod);
        (*cont)++;
        AlterarGlobal ("cont_prod.txt",cont);
        MensajeExito(boton,"PRODUCTO REGISTRADO EXITOSAMENTE");
    }
}

void Cerrar(GtkButton *boton, gpointer data) {
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    gint indice = gtk_notebook_get_current_page(notebook);
    Notebooks(nt);

    if (indice != -1) {
        gtk_notebook_remove_page(notebook,indice);
    }
}

void AgregarProducto2(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[3]){
        GtkWidget *grid_prod = gtk_grid_new();
        GtkWidget *menu = gtk_label_new("AGREGAR PRODUCTOS");
        GtkWidget *ingresar = gtk_button_new_with_label("OK");
        GtkWidget *regresar = gtk_button_new_with_label("REGRESAR");
        GtkWidget *textbox_nomb = gtk_entry_new();
        GtkWidget *textbox_precio = gtk_entry_new();
        GtkWidget *textbox_cantidad = gtk_entry_new();
        GtkWidget *mensaje,*mensaje2,*mensaje3,*mensaje4;

        printf ("USTED SE ENCUENTRA EN: ACCESO PRODUCTOS\n\n");

        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(menu,fuente);

        gtk_grid_attach(GTK_GRID(grid_prod),menu,0,0,1,1);
        gtk_grid_set_row_spacing(GTK_GRID(grid_prod),70);

        pango_font_description_set_size(fuente, EstablecerFuente(3) * PANGO_SCALE);
        mensaje2 = gtk_label_new("INGRESE EL NOMBRE DEL PRODUCTO:");
        mensaje3 = gtk_label_new("INGRESE EL PRECIO DEL PRODUCTO EN BOLIVARES:");
        mensaje4 = gtk_label_new("INGRESE LA CANTIDAD EXISTENTE DEL PRODUCTO:");

        gtk_widget_modify_font(mensaje2,fuente);
        gtk_widget_modify_font(mensaje3,fuente);
        gtk_widget_modify_font(mensaje4,fuente);

        gtk_entry_set_visibility(GTK_ENTRY(textbox_nomb),true);
        gtk_entry_set_visibility(GTK_ENTRY(textbox_precio),true);
        gtk_entry_set_visibility(GTK_ENTRY(textbox_cantidad),true);
        gtk_grid_attach(GTK_GRID(grid_prod),mensaje2,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),textbox_nomb,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),mensaje3,0,5,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),textbox_precio,0,6,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),mensaje4,0,7,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),textbox_cantidad,0,8,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),ingresar,0,9,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),regresar,0,10,1,1);


        g_signal_connect(GTK_BUTTON(ingresar),"clicked",G_CALLBACK(EntradaNombre),textbox_nomb);
        g_signal_connect(GTK_BUTTON(ingresar),"clicked",G_CALLBACK(EntradaPrecio),textbox_precio);
        g_signal_connect(GTK_BUTTON(ingresar),"clicked",G_CALLBACK(EntradaCantidad),textbox_cantidad);
        g_signal_connect(GTK_BUTTON(ingresar),"clicked",G_CALLBACK(RegistroProducto),NULL);
        g_signal_connect(GTK_BUTTON(regresar),"clicked",G_CALLBACK(Cerrar),notebook);

        gtk_entry_set_text(GTK_ENTRY(textbox_nomb),"");

        gtk_widget_set_halign(GTK_GRID(grid_prod),GTK_ALIGN_CENTER);

        gtk_grid_set_row_spacing(GTK_GRID(grid_prod),30);

        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_prod,gtk_label_new("AGREGAR PRODUCTOS"));

        gtk_widget_show_all(grid_prod);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);

        nt[3] = false;
    }
}

void AgregarProducto(GtkButton* boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    printf ("ACCESO A AGREGAR PRODUCTOS\n");

    AgregarProducto2(notebook,fuente);
}

bool ExisteCodigo (int codigo){
    bool comp = false;

    if (*cont == 0){
        hayproductos = false;
    }

    for (int i = 0; i < *cont; i++){
        if (codigo == vector_prod[i].codigo)
            comp = true;
    }

    return comp;
}

void ActualizarClientes (const char *nombre,CLI vector []){
    FILE* sobrescribir = fopen (nombre,"w");

    if (sobrescribir == NULL){
        printf ("ERROR FATAL AL SOBRESCRIBIR LOS DATOS DEL FICHERO\n");
        gtk_main_quit();
    }
    else{
        for (int i = 0; i<*cont_c;i++){
            fprintf(sobrescribir,"Codigo %d Nombre %s Apellido %s Cedula %ld Direccion %s Numero Telefonico 0%d-%ld Compras %d\n",
                vector[i].codigo,vector[i].nombre,vector[i].apellido,vector[i].cedula,
                vector[i].direccion,vector[i].numeral,vector[i].telefono,vector[i].ventas);
        }
    }

    fclose(sobrescribir);
}

void ActualizarProductos(const char *nombre, PROD vector[]){
    FILE* sobrescribir = fopen (nombre,"w");

    if (sobrescribir == NULL){
        printf ("ERROR FATAL AL SOBRESCRIBIR LOS DATOS DEL FICHERO\n");
        gtk_main_quit();
    }
    else{
        for (int i = 0; i<*cont;i++){
            fprintf(sobrescribir, "Codigo %d Nombre %s Cantidad %d Precio %.2f Dolares: %.2f Euro: %.2f Peso %.2f Dia %d Compras %d\n",vector[i].codigo,
                vector[i].descripcion,vector[i].cantidad,vector[i].precio,vector[i].dolar,vector[i].euro,vector[i].peso,vector[i].dia,vector[i].compras);
        }
    }

    fclose(sobrescribir);
}

void EliminarCodigo (int codigo){
    if (codigo == *cont)
        (*cont)--;
    else{
        for (int i = codigo; i < *cont-1;i++){
			vector_prod[i].codigo = vector_prod[i+1].codigo - 1;
			strcpy (vector_prod[i].descripcion,vector_prod[i+1].descripcion);
			vector_prod[i].cantidad = vector_prod[i+1].cantidad;
			vector_prod[i].precio = vector_prod[i+1].precio;
			vector_prod[i].dolar = vector_prod[i+1].dolar;
			vector_prod[i].euro = vector_prod[i+1].euro;
			vector_prod[i].peso = vector_prod[i+1].peso;
		}
		(*cont)--;
		ActualizarProductos ("productos.txt",vector_prod);
    }
}

void Eliminacion(GtkWidget *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL || strlen(texto) >= 50){
        MensajeError(boton,"CODIGO INCORRECTO");

    }
    else{
        esnumero = ComprobarDigito(texto,0);//edel: si lo que ingresas es un flotante y te esta dando error cambia a 1
        if (esnumero == false){
            MensajeError(boton,"ERROR, EL CODIGO NO PUEDE CONTENER LETRAS");
        }
        else{
            int numero = atoi(texto);
            if (ExisteCodigo(numero) == false){
                if (hayproductos == false){
                    MensajeError(boton,"USTED HA ELIMINADO TODOS LOS PRODUCTOS REGISTRADOS");
                    MensajeError(boton,"INGRESE PRODUCTOS NUEVAMENTE PARA EMPLEAR ESTA FUNCION");
                }
                else
                    MensajeError(boton,"EL CODIGO NO EXISTE");
            }
            else{
                EliminarCodigo (numero - 1);
                AlterarGlobal("cont_prod.txt",cont);
                MensajeExito(boton,"PRODUCTO ELIMINADO");
            }
        }
    }
}

void EliminarProducto2(GtkNotebook *notebook,PangoFontDescription*fuente){
    if (nt[2]){
        GtkWidget *grid_prod = gtk_grid_new();
        GtkWidget *menu = gtk_label_new("ELIMINAR PRODUCTOS");
        GtkWidget *mensaje = gtk_label_new("INGRESE EL CODIGO DEL PRODUCTO A ELIMINAR:");
        GtkWidget *textbox = gtk_entry_new();
        GtkWidget *eliminar = gtk_button_new_with_label("CONFIRMAR");
        GtkWidget *consultar = gtk_button_new_with_label("CONSULTAR PRODUCTOS REGISTRADOS");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");

        printf ("USTED SE ENCUENTRA EN: ELIMINAR PRODUCTOS\n");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(menu,fuente);
        pango_font_description_set_size(fuente, EstablecerFuente(3) * PANGO_SCALE);
        gtk_widget_modify_font(mensaje,fuente);
        gtk_grid_attach(GTK_GRID(grid_prod),menu,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),mensaje,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),textbox,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),eliminar,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),consultar,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),regreso,0,5,1,1);
        gtk_grid_set_row_spacing(GTK_GRID(grid_prod),30);
        gtk_widget_set_halign(GTK_GRID(grid_prod),GTK_ALIGN_CENTER);

        g_signal_connect(GTK_BUTTON(eliminar),"clicked",G_CALLBACK(Eliminacion),textbox);
        g_signal_connect(GTK_BUTTON(consultar),"clicked",G_CALLBACK(ConsultarProducto2),notebook);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);

        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_prod,gtk_label_new("ELIMINAR PRODUCTOS"));

        gtk_widget_show_all(grid_prod);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[2] = false;
    }
}

void EliminarProducto(GtkButton* boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");

    if (hayproductos == false)
        MensajeError(notebook,"PRIMERO CARGUE LOS PRODUCTOS ANTES DE PODER ELIMINARLOS");
    else{
        printf ("ACCESO A ELIMINAR PRODUCTOS\n");

        EliminarProducto2(notebook,fuente);
    }
}

void EntradaCodigo (GtkButton* boton, gpointer data){

    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL)
            MensajeError(boton,"EL CODIGO DEL PRODUCTO NO PUEDE SER NULO");
    else{
        esnumero = ComprobarDigito(texto,0);//edel: si lo que ingresas es un flotante y te esta dando error cambia a 1
        if (esnumero == false){
            MensajeError(boton,"EL CODIGO INGRESADO ES INCORRECTO");
        }
        else{
            int codigo = atoi(texto);
            if (ExisteCodigo(codigo) == false || codigo == 0)
                MensajeError(boton,"NO SE PUEDE MODIFICAR UN PRODUCTO SI NO EXISTE");
            else{
                modificacion = true;
                codigo_mod = codigo-1;
            }

        }
    }

}

void ModificarPrecio (GtkButton* boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    if (strlen(texto) == 0 || texto == NULL){
        MensajeExito(boton,"NO SE MODIFICARA EL PRECIO DEL PRODUCTO PUESTO QUE ESTE ES NULO");
        modificacion = false;
    }
    else{
        esnumero = ComprobarDigito(texto,0);
        if (esnumero == false){
            MensajeError(boton,"EL PRODUCTO NO PUEDE TENER PRECIOS INCORRECTOS");
            modificacion = false;
        }
        else{
            float num = atof(texto);
            if (num <= 5){
                MensajeError(boton,"PRECIO INCORRECTO");
                modificacion = false;
            }
            else
                temp_precio = num;
        }

    }

}

void ModificarCantidad(GtkButton* boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    if (strlen(texto) == 0 || texto == NULL){
        MensajeError(boton,"LA CANTIDAD A MODIFICAR NO PUEDE SER NULA");
        modificacion = false;
    }
    else{
        esnumero = ComprobarDigito(texto,1);
        if (esnumero == false){
            MensajeError(boton,"VALORES DE CANTIDAD INCORRECTOS");
            nombrecorrecto = false;
        }
        else{
            int cant = atoi(texto);
            if (cant <= vector_prod[codigo_mod].cantidad){
                MensajeError(boton,"NO SE PUEDE COLOCAR UNA CANTIDAD MENOR O IGUAL A LA PREVIAMENTE ESTABLECIDA");
                modificacion = false;
            }
            else
                temp_cant = cant;

        }
    }
}

void RegistrarModificacion (GtkWidget *boton){
    if (modificacion){
        vector_prod[codigo_mod].cantidad = temp_cant;
        vector_prod[codigo_mod].precio = temp_precio;

        vector_prod[codigo_mod].dolar = temp_precio / DOLAR;
        vector_prod[codigo_mod].euro = temp_precio / EURO;
        vector_prod[codigo_mod].peso = temp_precio / PESO;

        ActualizarProductos ("productos.txt",vector_prod);
        MensajeExito(boton,"MODIFICACION REALIZADA EXITOSAMENTE");
    }
}

void ModificarProducto2(GtkNotebook *notebook,PangoFontDescription*fuente){
    if (nt[4]){
        GtkWidget *grid_prod = gtk_grid_new();
        GtkWidget *menu = gtk_label_new("MODIFICAR PRODUCTOS");
        GtkWidget *textbox = gtk_entry_new();
        GtkWidget *codigo = gtk_label_new("INGRESE EL CODIGO DEL PRODUCTO A MODIFICAR:");
        GtkWidget *boton = gtk_button_new_with_label("OK");
        GtkWidget *mensaje = gtk_label_new("INGRESE EL PRECIO A MODIFICAR:");
        GtkWidget *mensaje3 = gtk_label_new("INGRESE LA CANTIDAD A MODIFICAR:");
        GtkWidget *precio = gtk_entry_new();
        GtkWidget *cant = gtk_entry_new();
        GtkWidget *productos = gtk_button_new_with_label("CONSULTAR PRODUCTOS");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");

        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(menu,fuente);

        pango_font_description_set_size(fuente, EstablecerFuente(3) * PANGO_SCALE);
        gtk_widget_modify_font(codigo,fuente);
        gtk_widget_modify_font(mensaje,fuente);
        gtk_widget_modify_font(mensaje3,fuente);

        gtk_grid_attach(GTK_GRID(grid_prod),menu,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),codigo,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),textbox,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),mensaje,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),precio,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),mensaje3,0,5,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),cant,0,6,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),boton,0,7,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),productos,0,8,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),regreso,0,9,1,1);

        g_signal_connect(GTK_BUTTON(boton),"clicked",G_CALLBACK(EntradaCodigo),textbox);
        g_signal_connect(GTK_BUTTON(boton),"clicked",G_CALLBACK(ModificarPrecio),precio);
        g_signal_connect(GTK_BUTTON(boton),"clicked",G_CALLBACK(ModificarCantidad),cant);
        g_signal_connect(GTK_BUTTON(boton),"clicked",G_CALLBACK(RegistrarModificacion),NULL);
        g_signal_connect(GTK_BUTTON(productos),"clicked",G_CALLBACK(ConsultarProducto2),NULL);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);



        gtk_widget_set_halign(GTK_GRID(grid_prod),GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(GTK_GRID(grid_prod),20);

        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_prod,gtk_label_new("MODIFICAR PRODUCTOS"));
        gtk_widget_show_all(grid_prod);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[4] = false;
    }

}

void ModificarProducto(GtkButton* boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");

    if (hayproductos == false)
        MensajeError(notebook,"PRIMERO CARGUE LOS PRODUCTOS ANTES DE PODER MODIFICARLOS");
    else{
        printf ("ACCESO A MODIFICAR PRODUCTOS\n");

        ModificarProducto2(notebook,fuente);
    }
}

void ConsultarProducto2(GtkNotebook *notebook,PangoFontDescription*fuente){
    GtkWidget *dialog = gtk_dialog_new_with_buttons("PRODUCTOS REGISTRADOS",
                                                    GTK_WINDOW(gtk_widget_get_toplevel(ventana)),
                                                    GTK_DIALOG_MODAL,
                                                    "Cerrar",
                                                    GTK_RESPONSE_CLOSE,
                                                    NULL);
    GtkWidget *scroll = gtk_scrolled_window_new(NULL,NULL);
    gtk_widget_set_size_request(scroll,800,500);
    // josue: el scroll es la barrita q sale al lado para bajar o subir la info

    GtkWidget *texto = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(texto), FALSE);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(texto), FALSE);

    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(texto));

    PangoFontDescription *fuentes = pango_font_description_from_string("Comic Sans Ms 12");
    gtk_widget_override_font(texto, fuentes);
    pango_font_description_free(fuentes);


    for (int i = 0; i < *cont; i++) {
        char elemento [500];
        snprintf(elemento, sizeof(elemento), "Codigo: %d Nombre: %s Cantidad: %d Precio: %.2f Dolar: %.2f Euro: %.2f Pesos: %.2f Compras: %d\n",
                 vector_prod[i].codigo,vector_prod[i].descripcion,vector_prod[i].cantidad,
                 vector_prod[i].precio,vector_prod[i].dolar,vector_prod[i].euro,vector_prod[i].peso,vector_prod[i].compras);
        gtk_text_buffer_insert_at_cursor(buffer, elemento, -1);
    }

    gtk_container_add(GTK_CONTAINER(scroll), texto);
    GtkWidget *productos = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_container_add(GTK_CONTAINER(productos), scroll);

    gtk_widget_show_all(dialog);

    gtk_dialog_run(GTK_DIALOG(dialog));

    gtk_widget_destroy(dialog);
}

void ConsultarProducto(GtkButton* boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");

    if (hayproductos == false)
        MensajeError(notebook,"PRIMERO CARGUE LOS PRODUCTOS ANTES DE PODER CONSULTARLOS");
    else{
        printf ("ACCESO A CONSULTAR PRODUCTOS\n");

        ConsultarProducto2(notebook,fuente);
    }

}

void Productos(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[1]){
        GtkWidget *grid_prod = gtk_grid_new();
        GtkWidget *menu = gtk_label_new("MENU PRODUCTOS");
        GtkWidget *agregar = gtk_button_new_with_label("AGREGAR PRODUCTO");
        GtkWidget *eliminar = gtk_button_new_with_label("ELIMINAR PRODUCTO");
        GtkWidget *modificar = gtk_button_new_with_label("MODIFICAR PRODUCTO");
        GtkWidget *consultar = gtk_button_new_with_label ("CONSULTAR PRODUCTO");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        printf ("USTED SE ENCUENTRA EN: ACCESO PRODUCTOS\n\n");

        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(menu,fuente);

        gtk_grid_attach(GTK_GRID(grid_prod),menu,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),agregar,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),modificar,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),consultar,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),eliminar,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_prod),regreso,0,5,1,1);
        gtk_widget_set_halign(GTK_GRID(grid_prod),GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(GTK_GRID(grid_prod),70);

        g_signal_connect(GTK_BUTTON(agregar),"clicked",G_CALLBACK(AgregarProducto),notebook);
        g_signal_connect(GTK_BUTTON(eliminar),"clicked",G_CALLBACK(EliminarProducto),notebook);
        g_signal_connect(GTK_BUTTON(modificar),"clicked",G_CALLBACK(ModificarProducto),notebook);
        g_signal_connect(GTK_BUTTON(consultar),"clicked",G_CALLBACK(ConsultarProducto),notebook);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);


        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_prod,gtk_label_new("PRODUCTOS"));
        gtk_widget_show_all(grid_prod);

        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[1] = false;
    }
}


void MenuProducto(GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    printf ("ACCESO A MENU PRODUCTOS\n");

    Productos(notebook,fuente);
}

// logica modulo 1 (productos)

bool HayDigito (const char *texto, int longitud){
    bool comp = true;
    for (int i = 0; i< longitud;i++){
        if (isdigit(texto[i])){
            comp = false;
            break;
        }
    }
    return (comp);
}

bool HayLetra (const char *texto, int longitud){
    bool comp = true;
    for (int i = 0; i< longitud;i++){
        if (!isdigit(texto[i])){
            comp = false;
            break;
        }
    }
    return (comp);
}

bool ExisteCedula(long int cedula){
    bool existe = true;
    if (*cont_e != 0){
        for (int i = 0; i<cont_emp;i++){
            if (cedula == vector_emp[i].cedula){
                existe = false;
                break;
            }
        }
    }
    return (existe);
}

void ComprobarCedula(GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    if (strlen(texto) == 0 || texto == NULL){
        MensajeError(boton,"CEDULA INEXISTENTE");
        empleados = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayLetra(texto,longitud) == false){
            MensajeError(boton,"CEDULA INCORRECTA");
            empleados = false;
        }
        else{
            long int cedula;
            char *endptr;

            cedula = strtol(texto,&endptr,10);
            if (ExisteCedula(cedula) == false){
                MensajeError(boton,"TRABAJADOR YA REGISTRADO");
                empleados = false;
            }else{
                vector_emp[*cont_e].cedula = cedula;
            }
        }
    }
}

void ComprobarApellido(GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 70){
        MensajeError(boton,"APELLIDO INEXISTENTE");
        empleados = false;

    }
    else{
        int longitud = strlen(texto);
        if (HayDigito(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false){
            MensajeError(boton,"APELLIDO INCORRECTO");
            empleados = false;

        }
        else{
            strcpy(vector_emp[*cont_e].apellido,texto);
        }
    }
}

void ComprobarNombre(GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    empleados = true;

    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 60){
        MensajeError(boton,"NOMBRE INEXISTENTE O INVALIDO");
        empleados = false;

    }
    else{
        int longitud = strlen(texto);
        if (HayDigito(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false){
            MensajeError(boton,"NOMBRE INCORRECTO");
            empleados = false;

        }
        else{
            strcpy(vector_emp[*cont_e].nombre,texto);
        }
    }
}

void ComprobarNumeral(GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL){
        MensajeError(boton,"EL NUMERAL NO PUEDE SER NULO");
        empleados = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayLetra(texto,longitud) == false){
            MensajeError(boton,"EL NUMERAL NO PUEDE CONTENER ELEMENTOS DISTINTOS DE NUMEROS");
            empleados = false;
        }
        else{
            int num = atoi(texto);
            if (num < 412 || num > 426){
                MensajeError(boton,"EL NUMERAL NO PUEDE SER MENOR A 0412 O MAYOR A 0426");
                empleados = false;
            }
            else{
                vector_emp[*cont_e].numeral = num;
            }

        }

    }
}

void ComprobarTelefono (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL){
        MensajeError(boton,"EL NUMERO DE TELEFONO NO PUEDE SER NULO");
        empleados = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayLetra(texto,longitud) == false){
            MensajeError(boton,"EL NUMERO DE TELEFONO NO PUEDE CONTENER LETRAS");
            empleados = false;
        }
        else{
            long int tel;
            char *endptr;

            tel = strtol(texto,&endptr,10);

            if (tel < 1000000 || tel > 9999999){
                MensajeError(boton,"TELEFONO INCORRECTO");
                empleados = false;
            }
            else{
                vector_emp[*cont_e].telefono = tel;
            }

        }

    }
}

void ComprobarDireccion (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 100){
        MensajeError(boton,"DIRECCION INEXISTENTE O INVALIDA");
        empleados = false;
    }
    else{
        strcpy(vector_emp[*cont_e].direccion,texto);
    }
}

void ComprobarCargo (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 40){
        MensajeError(boton,"CARGO INEXISTENTE O INCORRECTO");
        empleados = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayDigito(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false){
            MensajeError (boton,"EL CARGO NO PUEDE CONTENER VALORES NUMERICOS O ESPACIOS EN BLANCO");
            empleados = false;
        }
        else
            strcpy(vector_emp[*cont_e].cargo,texto);
    }
}

void RegistroEmpleado(GtkButton *boton, gpointer data){
    if (empleados == true){
        hayempleados = true;
        MensajeExito(boton,"EMPLEADO REGISTRADO EXITOSAMENTE");
        printf ("\n\n");
        vector_emp[*cont_e].codigo = *cont_e + 1;
        GuardarEmpleados ("empleados.txt",vector_emp);
        (*cont_e)++;
        AlterarGlobal("cont_emp.txt",cont_e);
    }
}

void ComprobarApellido3(GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 70){
        MensajeError(boton,"APELLIDO INEXISTENTE");
        empleados = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayDigito(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false){
            MensajeError(boton,"EL APELLIDO ES INCORRECTO O CONTIENE ESPACIOS EN BLANCO");
            empleados = false;
        }
        else{
            strcpy(vector_emp[*cont_e].apellido,texto);
        }
    }
}

void ComprobarNombre3(GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    empleados = true;

    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 60){
        MensajeError(boton,"NOMBRE INEXISTENTE O INVALIDO");
        empleados = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayDigito(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false){
            MensajeError(boton,"EL NOMBRE ES INCORRECTO O CONTIENE ESPACIOS EN BLANCO");
            empleados = false;
        }
        else{
            strcpy(vector_emp[*cont_e].nombre,texto);
        }
    }
}

void ComprobarNumeral3(GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL){
        MensajeError(boton,"EL NUMERAL NO PUEDE SER NULO");
        empleados = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayLetra(texto,longitud) == false){
            MensajeError(boton,"EL NUMERAL NO PUEDE CONTENER ELEMENTOS DISTINTOS DE NUMEROS");
            empleados = false;
        }
        else{
            int num = atoi(texto);
            if (num < 412 || num > 426){
                MensajeError(boton,"EL NUMERAL NO PUEDE SER MENOR A 0412 O MAYOR A 0426");
                empleados = false;
            }
            else{
                vector_emp[*cont_e].numeral = num;
            }

        }

    }
}

void ComprobarTelefono3 (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL){
        MensajeError(boton,"EL NUMERO DE TELEFONO NO PUEDE SER NULO");
        empleados = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayLetra(texto,longitud) == false){
            MensajeError(boton,"EL NUMERO DE TELEFONO NO PUEDE CONTENER LETRAS");
            empleados = false;
        }
        else{
            long int tel;
            char *endptr;

            tel = strtol(texto,&endptr,10);

            if (tel < 1000000 || tel > 9999999){
                MensajeError(boton,"TELEFONO INCORRECTO");
                empleados = false;
            }
            else{
                vector_emp[*cont_e].telefono = tel;
            }

        }

    }
}

void ComprobarDireccion3 (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 100){
        MensajeError(boton,"DIRECCION INEXISTENTE O INVALIDA");
        empleados = false;
    }
    else{
        int longitud = strlen(texto);
        if (ComprobarEspacio(texto,longitud) == false){
		MensajeError(boton,"LA DIRECCION NO PUEDE CONTENER ESPACIOS EN BLANCO");
		empleados = false;
	}
        else
            strcpy(vector_emp[*cont_e].direccion,texto);
    }
}

void AgregarEmpleado2(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[10]){
        GtkWidget *grid_emp = gtk_grid_new();
        GtkWidget *mensaje = gtk_label_new("AGREGAR EMPLEADOS");
        GtkWidget *nombre = gtk_label_new("INGRESE EL NOMBRE DEL EMPLEADO");
        GtkWidget *e_nombre = gtk_entry_new();
        GtkWidget *apellido = gtk_label_new("INGRESE EL APELLIDO DEL EMPLEADO");
        GtkWidget *e_apellido = gtk_entry_new();
        GtkWidget *cedula = gtk_label_new("INGRESE LA CEDULA DEL EMPLEADO");
        GtkWidget *e_cedula = gtk_entry_new();
        GtkWidget *numeral = gtk_label_new("INGRESE EL NUMERAL TELEFONICO DE EMPLEADO EJEMPLO: 0412");
        GtkWidget *e_numeral = gtk_entry_new();
        GtkWidget *telefono = gtk_label_new("INGRESE EL NUMERO TELEFONICO DEL EMPLEADO");
        GtkWidget *e_telefono = gtk_entry_new();
        GtkWidget *direccion = gtk_label_new("INGRESE LA DIRECCION DEL EMPLEADO");
        GtkWidget *e_direccion = gtk_entry_new();
        GtkWidget *cargo = gtk_label_new("INGRESE EL CARGO DEL EMPLEADO");
        GtkWidget *e_cargo = gtk_entry_new();
        GtkWidget *ok = gtk_button_new_with_label("CONFIRMAR");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");


        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(mensaje,fuente);
        gtk_grid_attach(GTK_GRID(grid_emp),mensaje,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),nombre,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),e_nombre,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),apellido,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),e_apellido,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),cedula,0,5,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),e_cedula,0,6,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),numeral,0,7,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),e_numeral,0,8,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),telefono,0,9,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),e_telefono,0,10,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),direccion,0,11,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),e_direccion,0,12,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),cargo,0,13,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),e_cargo,0,14,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),ok,0,15,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),regreso,0,16,1,1);

        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(ComprobarNombre3),e_nombre);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(ComprobarApellido3),e_apellido);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(ComprobarCedula),e_cedula);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(ComprobarNumeral3),e_numeral);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(ComprobarTelefono3),e_telefono);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(ComprobarDireccion3),e_direccion);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(ComprobarCargo),e_cargo);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(RegistroEmpleado),NULL);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);

        gtk_widget_set_halign(GTK_GRID(grid_emp),GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(GTK_GRID(grid_emp),10);
        gtk_notebook_append_page(notebook,grid_emp,gtk_label_new("AGREGAR EMPLEADOS"));
        gtk_widget_show_all(grid_emp);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[10] = false;
    }
}

void AgregarEmpleado(GtkButton* boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    printf ("ACCESO A AGREGAR EMPLEADOS\n");

    AgregarEmpleado2(notebook,fuente);
}

bool ExisteCodigoEmpleado(int numero){
    for (int i = 0; i < *cont_e; i++){
        if (numero == vector_emp[i].codigo)
            return true;
    }
    return false;
}

void BorrarEmpleado(int numero){
    if (numero == *cont_e)
        (*cont_e)--;
    else{
        for (int i = numero; i < *cont_e-1;i++){
            vector_emp[i].codigo = vector_emp[i+1].codigo - 1;
            strcpy(vector_emp[i].nombre,vector_emp[i+1].nombre);
            strcpy(vector_emp[i].apellido,vector_emp[i+1].apellido);
            vector_emp[i].cedula = vector_emp[i+1].cedula;
            strcpy(vector_emp[i].direccion,vector_emp[i+1].direccion);
            strcpy(vector_emp[i].cargo,vector_emp[i+1].cargo);
            vector_emp[i].numeral = vector_emp[i+1].numeral;
            vector_emp[i].telefono = vector_emp[i+1].telefono;
        }
        (*cont_e)--;
        ActualizarEmpleados("empleados.txt",vector_emp);
    }
}

void ExisteEmpleado(GtkWidget *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    if (*cont_e == 0)
        hayempleados = false;
    if (strlen(texto) == 0 || texto == NULL || strlen(texto) >= 50){
        MensajeError(boton,"CODIGO INCORRECTO");

    }
    else{
        esnumero = ComprobarDigito(texto,0);
        if (esnumero == false){
            MensajeError(boton,"ERROR, EL CODIGO NO PUEDE CONTENER LETRAS");
        }
        else{
            int numero = atoi(texto);
            if (ExisteCodigoEmpleado(numero) == false){
                if (hayempleados == false){
                    MensajeError(boton,"USTED HA ELIMINADO TODOS LOS EMPLEADOS REGISTRADOS");
                    MensajeError(boton,"INGRESE EMPLEADOS NUEVAMENTE PARA EMPLEAR ESTA FUNCION");
                }
                else
                    MensajeError(boton,"EL CODIGO NO EXISTE");
            }
            else{
                BorrarEmpleado(numero - 1);
                AlterarGlobal("cont_emp.txt",cont_e);
                MensajeExito(boton,"EMPLEADO ELIMINADO");
            }
        }
    }
}
void EliminarEmpleado2 (GtkNotebook *notebook, PangoFontDescription *fuente){
    if (nt[14]){
        GtkWidget *grid_emp = gtk_grid_new();
        GtkWidget *titulo = gtk_label_new("ELIMINAR EMPLEADOS");
        GtkWidget *consultar = gtk_button_new_with_label("CONSULTAR EMPLEADOS REGISTRADOS");
        GtkWidget *codigo = gtk_label_new("INGRESE EL CODIGO DEL EMPLEADO A ELIMINAR");
        GtkWidget *e_codigo = gtk_entry_new();
        GtkWidget *confirmar = gtk_button_new_with_label("CONFIRMAR");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(titulo,fuente);
        pango_font_description_set_size(fuente, EstablecerFuente(2) * PANGO_SCALE);
        gtk_widget_modify_font(codigo,fuente);

        gtk_grid_attach(GTK_GRID(grid_emp),titulo,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),codigo,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),e_codigo,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),confirmar,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),consultar,0,5,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),regreso,0,6,1,1);

        gtk_grid_set_row_spacing(GTK_GRID(grid_emp),30);
        gtk_widget_set_halign(GTK_GRID(grid_emp),GTK_ALIGN_CENTER);
        g_signal_connect(GTK_BUTTON(confirmar),"clicked",G_CALLBACK(ExisteEmpleado),e_codigo);
        g_signal_connect(GTK_BUTTON(consultar),"clicked",G_CALLBACK(ConsultarEmpleado2),notebook);

        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);

        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_emp,gtk_label_new("ELIMINAR EMPLEADOS"));
        gtk_widget_show_all(grid_emp);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[14] = false;
    }
}

void ConsultarEmpleado2(GtkNotebook *notebook,PangoFontDescription *fuente){
    GtkWidget *dialog = gtk_dialog_new_with_buttons("EMPLEADOS REGISTRADOS",
                                                    GTK_WINDOW(gtk_widget_get_toplevel(ventana)),
                                                    GTK_DIALOG_MODAL,
                                                    "Cerrar",
                                                    GTK_RESPONSE_CLOSE,
                                                    NULL);
    GtkWidget *scroll = gtk_scrolled_window_new(NULL,NULL);
    gtk_widget_set_size_request(scroll,1200,400);

    GtkWidget *texto = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(texto), FALSE);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(texto), FALSE);

    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(texto));

    PangoFontDescription *fuentes = pango_font_description_from_string("Comic Sans Ms 12");
    gtk_widget_override_font(texto, fuentes);
    pango_font_description_free(fuentes);

    for (int i = 0; i < *cont_e; i++) {
        char elemento [500];
        snprintf(elemento, sizeof(elemento),"Codigo %d Nombre %s Apellido %s Cedula %ld Numero Telefonico 0%d-%ld Direccion %s Cargo %s\n",
                 vector_emp[i].codigo,vector_emp[i].nombre,vector_emp[i].apellido,
                 vector_emp[i].cedula,vector_emp[i].numeral,vector_emp[i].telefono,
                 vector_emp[i].direccion,vector_emp[i].cargo);

        gtk_text_buffer_insert_at_cursor(buffer, elemento, -1);
    }

    gtk_container_add(GTK_CONTAINER(scroll), texto);
    GtkWidget *productos = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_container_add(GTK_CONTAINER(productos), scroll);
    gtk_widget_show_all(dialog);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

void ConsultarEmpleado (GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");

    if (hayempleados == false)
        MensajeError(notebook,"PRIMERO REGISTRE LOS EMPLEADOS ANTES DE PODER CONSULTARLOS");
    else{
        printf ("ACCESO A CONSULTAR EMPLEADOS\n");
        ConsultarEmpleado2(notebook,fuente);
    }
}

void EliminarEmpleado(GtkButton* boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    printf ("ACCESO A ELIMINAR EMPLEADOS\n");
    if (hayempleados == true){
        EliminarEmpleado2(notebook,fuente);
    }
    else
        MensajeError(boton,"DEBE REGISTRAR EMPLEADOS ANTES DE PODER ELIMINARLOS");
}

void CodigoEmpleado (GtkWidget *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    modificacion = true;

    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 10){
        MensajeError(boton,"CODIGO INCORRECTO O NULO");
        modificacion = false;
    }
    else{
        int longitud = strlen (texto);
        if (HayLetra(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false){
            MensajeError(boton,"EL CODIGO DEL EMPLEADO A MODIFICAR NO PUEDE CONTENER LETRAS O ESPACIOS EN BLANCO");
            modificacion = false;
        }
        else{
            int codigo = atoi(texto);
            if (ExisteCodigoEmpleado(codigo) == false){
                MensajeError(boton,"EL EMPLEADO NO EXISTE");
                modificacion = false;
            }
            else
                codigo_mod = codigo;
        }
    }
}

void NumeralEmpleado (GtkWidget *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 10){
        MensajeError(boton,"NUMERAL INCORRECTO O NULO");
        modificacion = false;
    }
    else{
        esnumero = ComprobarDigito(texto,1);
        if (esnumero == false){
            MensajeError(boton,"EL NUMERAL NO PUEDE CONTENER ESPACIOS EN BLANCO O LETRAS");
            modificacion = false;
        }
        else{
            int num = atoi(texto);
            if (num < 412 || num > 426){
                MensajeError(boton,"NUMERAL INCORRECTO");
                modificacion = false;
            }
            else
              temp_cant = atoi(texto);
        }
    }
}

void TelefonoEmpleado(GtkWidget *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 10){
        MensajeError(boton,"TELEFONO INCORRECTO O NULO");
        modificacion = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayLetra(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false){
            MensajeError(boton,"EL TELEFONO NO PUEDE CONTENER LETRAS O ESPACIOS EN BLANCO");
            modificacion = false;
        }
        else{
            char *endptr;
            long int tel = strtol(texto,&endptr,10);
            if (tel < 1000000 || tel > 9999999){
                MensajeError(boton,"TELEFONO INCORRECTO");
                modificacion = false;
            }
            else
                temp_tel = tel;
        }
    }
}

void CargoEmpleado (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 30){
        MensajeError(boton,"CARGO INCORRECTO O NULO");
        modificacion = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayDigito (texto,longitud) == false || ComprobarEspacio(texto,longitud) == false){
            MensajeError(boton,"EL CARGO NO PUEDE CONTENER ESPACIOS EN BLANCO O NUMEROS");
            modificacion = false;
        }
        else
            strcpy(temp_nombre,texto);

    }
}

void DireccionEmpleado (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 80){
        MensajeError(boton,"DIRECCION INCORRECTA O NULO");
        modificacion = false;
    }
    else{
        int longitud = strlen(texto);
        if (ComprobarEspacio(texto,longitud) == false){
            MensajeError(boton,"LA DIRECCION NO PUEDE CONTENER ESPACIOS EN BLANCO");
            modificacion = false;
        }
        else
            strcpy(temp_direccion,texto);
    }
}

void ModificacionEmpleado (GtkButton *boton, gpointer data){
    if (modificacion){
        MensajeExito(boton,"MODIFICACION EXITOSA");
        int pos;
        for (int i = 0; i < *cont_e;i++){
            if (codigo_mod == vector_emp[i].codigo){
                pos = vector_emp[i].codigo - 1;
                break;
            }
        }
        vector_emp[pos].numeral = temp_cant;
        vector_emp[pos].telefono = temp_tel;
        strcpy(vector_emp[pos].direccion,temp_direccion);
        strcpy(vector_emp[pos].cargo,temp_nombre);
        ActualizarEmpleados("empleados.txt",vector_emp);
    }
}

void ModificarEmpleado2 (GtkNotebook *notebook, PangoFontDescription *fuente){
    if (nt[15]){
        GtkWidget *grid_emp = gtk_grid_new();
        GtkWidget *titulo = gtk_label_new("MODIFICAR EMPLEADOS");
        GtkWidget *codigo = gtk_label_new("INGRESE EL CODIGO DEL EMPLEADO A MODIFICAR");
        GtkWidget *numeral = gtk_label_new("INGRESE EL NUEVO NUMERAL TELEFONICO");
        GtkWidget *telefono = gtk_label_new("INGRESE EL NUEVO NUMERO TELEFONICO");
        GtkWidget *direccion = gtk_label_new("INGRESE LA NUEVA DIRECCION");
        GtkWidget *cargo = gtk_label_new("INGRESE EL NUEVO CARGO");
        GtkWidget *e_codigo = gtk_entry_new();
        GtkWidget *e_numeral = gtk_entry_new();
        GtkWidget *e_telefono = gtk_entry_new();
        GtkWidget *e_direccion = gtk_entry_new();
        GtkWidget *e_cargo = gtk_entry_new();
        GtkWidget *confirmar = gtk_button_new_with_label("CONFIRMAR");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        // numeral, telefono, cargo, direccion (modificar)
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(titulo,fuente);
        pango_font_description_set_size(fuente, EstablecerFuente(3) * PANGO_SCALE);
        gtk_widget_modify_font(codigo,fuente);
        gtk_widget_modify_font(numeral,fuente);
        gtk_widget_modify_font(telefono,fuente);
        gtk_widget_modify_font(direccion,fuente);
        gtk_widget_modify_font(cargo,fuente);

        gtk_grid_attach(GTK_GRID(grid_emp),titulo,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),codigo,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),e_codigo,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),numeral,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),e_numeral,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),telefono,0,5,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),e_telefono,0,6,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),direccion,0,7,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),e_direccion,0,8,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),cargo,0,9,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),e_cargo,0,10,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),confirmar,0,11,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),regreso,0,12,1,1);

        g_signal_connect(GTK_BUTTON(confirmar),"clicked",G_CALLBACK(CodigoEmpleado),e_codigo);
        g_signal_connect(GTK_BUTTON(confirmar),"clicked",G_CALLBACK(NumeralEmpleado),e_numeral);
        g_signal_connect(GTK_BUTTON(confirmar),"clicked",G_CALLBACK(TelefonoEmpleado),e_telefono);
        g_signal_connect(GTK_BUTTON(confirmar),"clicked",G_CALLBACK(DireccionEmpleado),e_direccion);
        g_signal_connect(GTK_BUTTON(confirmar),"clicked",G_CALLBACK(CargoEmpleado),e_cargo);
        g_signal_connect(GTK_BUTTON(confirmar),"clicked",G_CALLBACK(ModificacionEmpleado),NULL);

        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);

        gtk_widget_set_halign(GTK_GRID(grid_emp),GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(GTK_GRID(grid_emp),20);
        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_emp,gtk_label_new("MODIFICAR EMPLEADO"));
        gtk_widget_show_all(grid_emp);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[15] = false;
    }
}

void ModificarEmpleado (GtkButton* boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    printf ("ACCESO A MODIFICAR EMPLEADOS\n");
    if (hayempleados == true){
        ModificarEmpleado2(notebook,fuente);
    }
    else
        MensajeError(boton,"DEBEN HABER EMPLEADOS ANTES DE PODER MODIFICARLOS");

}

void Empleados(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[5]){
        GtkWidget *grid_emp = gtk_grid_new();
        GtkWidget *texto = gtk_label_new("MENU EMPLEADOS");
        GtkWidget *agregar = gtk_button_new_with_label("AGREGAR EMPLEADOS");
        GtkWidget *eliminar = gtk_button_new_with_label("ELIMINAR EMPLEADOS");
        GtkWidget *modificar = gtk_button_new_with_label("MODIFICAR EMPLEADOS");
        GtkWidget *consultar = gtk_button_new_with_label("CONSULTAR EMPLEADOS");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(texto,fuente);

        gtk_grid_attach(GTK_GRID(grid_emp),texto,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),agregar,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),eliminar,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),modificar,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),consultar,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_emp),regreso,0,5,1,1);

        g_signal_connect(GTK_BUTTON(agregar),"clicked",G_CALLBACK(AgregarEmpleado),notebook);
        g_signal_connect(GTK_BUTTON(eliminar),"clicked",G_CALLBACK(EliminarEmpleado),notebook);
        g_signal_connect(GTK_BUTTON(consultar),"clicked",G_CALLBACK(ConsultarEmpleado),notebook);
        g_signal_connect(GTK_BUTTON(modificar),"clicked",G_CALLBACK(ModificarEmpleado),notebook);

        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);

        gtk_widget_set_halign(GTK_GRID(grid_emp),GTK_ALIGN_CENTER);

        gtk_grid_set_row_spacing(GTK_GRID(grid_emp),50);

        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_emp,gtk_label_new("EMPLEADOS"));

        gtk_widget_show_all(grid_emp);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[5] = false;
    }
}

void MenuEmpleado(GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    printf ("ACCESO A MENU EMPLEADOS\n");

    Empleados(notebook,fuente);
}
// logica modulo 2 empleados

void Carrito (GtkButton *boton, gpointer data){
    GtkTreeSelection *seleccion = GTK_TREE_SELECTION(g_object_get_data(G_OBJECT(boton), "seleccion"));
    GtkSpinButton *spin = GTK_SPIN_BUTTON(g_object_get_data(G_OBJECT(boton), "spin"));

    GtkTreeModel *modelo;
    GtkTreeIter iter;
    GtkWidget *dialog = GTK_WIDGET(data);

    if (gtk_tree_selection_get_selected(seleccion, &modelo, &iter)) {
        int codigo, stock;
        float precio;
        char nombre[50];

        gtk_tree_model_get(modelo, &iter,
                           0, &codigo,
                           1, nombre,
                           2, &stock,
                           3, &precio,
                           -1);

        int cant_p = gtk_spin_button_get_value_as_int(spin);

        if (cant_p >= stock){
            MensajeError(boton,"CANTIDAD NULA O SE ESTA COMPRANDO LA MERCANCIA DE MUESTRA");
            return;
        }// voy a dejar que siempre se quede al menos 1 producto en stock a modo de que esa es la muestra
        else{
            int canti = vector_venta[*ventas].cantidad;
            vector_prod[codigo - 1].compras++;
            vector_venta[*ventas].productos[canti].codigo = codigo;
            strcpy(vector_venta[*ventas].productos[canti].nombre,vector_prod[codigo-1].descripcion);
            vector_venta[*ventas].productos[canti].precio_u = precio;
            vector_venta[*ventas].productos[canti].cantidad = cant_p;

            vector_venta[*ventas].productos[canti].bolivares = precio * cant_p;
            vector_venta[*ventas].productos[canti].dolares = vector_prod[codigo - 1].dolar * cant_p;
            vector_venta[*ventas].productos[canti].euros = vector_prod[codigo - 1].euro * cant_p;
            vector_venta[*ventas].productos[canti].pesos = vector_prod[codigo - 1].peso * cant_p;

            vector_venta[*ventas].cantidad++;

            vector_prod[codigo - 1].cantidad -= cant_p;

            ArbolProductos();
            gtk_widget_destroy(dialog);
        }
    }
}

void TerminarVenta (GtkButton *boton, gpointer data){
    FILE *binario = fopen ("ventas.dat","ab");
    GtkWidget *dialog = GTK_WIDGET(data);


    if (binario == NULL){
        MensajeError(boton,"ERROR AL ABRIR EL ARCHIVO DE VENTAS");
        gtk_main_quit();
    }
    else{
        time_t t = (time(NULL));
        struct tm tm = *localtime(&t);

        int dia = tm.tm_mday;
        int mes = tm.tm_mon + 1;

        vector_venta[*ventas].codigo = *ventas + 1;
        strcpy(vector_venta[*ventas].nombre,vector_cli[codigo_v-1].nombre);
        strcpy(vector_venta[*ventas].apellido,vector_cli[codigo_v-1].apellido);
        vector_venta[*ventas].cedula = vector_cli[codigo_v-1].cedula;
        vector_venta[*ventas].dia = dia;
        vector_venta[*ventas].mes = mes;

        switch (vector_venta[*ventas].dia){
            case 1 ... 7:
                vector_venta[*ventas].semana = 1;
            break;

            case 8 ... 15:
                vector_venta[*ventas].semana = 2;
            break;

            case 16 ... 23:
                vector_venta [*ventas].semana = 3;
            break;

            default:
                vector_venta [*ventas].semana = 4;
        }

        vector_cli[codigo_v - 1].ventas++;
        ActualizarClientes("clientes.txt",vector_cli);
        ActualizarProductos("productos.txt",vector_prod);

        fwrite(&vector_venta[*ventas], sizeof(VE), 1, binario);
        fclose (binario);
        MensajeExito(boton,"VENTA EXITOSA");
        (*ventas)++;
        AlterarGlobal("cont_ventas.txt",ventas);
        vector_venta[*ventas].cantidad = 0;
        hayventa = true;
        gtk_widget_destroy(dialog);
    }
}

void ArbolProductos (void) {
    GtkTreeIter iter;
    GtkCellRenderer *renderizado;
    GtkTreeViewColumn *columnas;
    GtkTreeSelection *elegir;
    GtkWidget *boton = gtk_button_new_with_label("Seleccionar Producto");
    GtkWidget *cant;
    GtkWidget *confirmar = gtk_button_new_with_label("Confirmar Venta");

    GtkWidget *dialog = gtk_dialog_new_with_buttons("Carrito De Compras",
                                         GTK_WINDOW(ventana),
                                         GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
                                         "Cancelar Venta",
                                         GTK_RESPONSE_CANCEL,
                                         NULL);

    GtkWidget *contenido = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(contenido), vbox);
    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_widget_set_size_request(scroll,550,200);
    gtk_box_pack_start(GTK_BOX(vbox), scroll, TRUE, TRUE, 0);

    GtkWidget *arbol = gtk_tree_view_new();

    GtkWidget *almacen = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, G_TYPE_INT,G_TYPE_FLOAT);

    for (int i = 0; i < *cont; i++) {
        gtk_list_store_append(almacen, &iter);
        gtk_list_store_set(almacen, &iter,0,vector_prod[i].codigo,1,
                           vector_prod[i].descripcion,2,vector_prod[i].cantidad,3,
                           vector_prod[i].precio,-1);
    }

    gtk_tree_view_set_model(GTK_TREE_VIEW(arbol), GTK_TREE_MODEL(almacen));

    renderizado = gtk_cell_renderer_text_new();
    columnas = gtk_tree_view_column_new_with_attributes("Codigo", renderizado, "text", 0, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(arbol), columnas);

    renderizado = gtk_cell_renderer_text_new();
    columnas = gtk_tree_view_column_new_with_attributes("Nombre", renderizado, "text", 1, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(arbol), columnas);

    renderizado = gtk_cell_renderer_text_new();
    columnas = gtk_tree_view_column_new_with_attributes("Stock", renderizado, "text", 2, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(arbol), columnas);

    renderizado = gtk_cell_renderer_text_new();
    columnas = gtk_tree_view_column_new_with_attributes("Precio", renderizado, "text", 3, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(arbol), columnas);
    elegir = gtk_tree_view_get_selection(GTK_TREE_VIEW(arbol));

    GtkWidget *cancelar= gtk_dialog_get_widget_for_response(GTK_DIALOG(dialog), GTK_RESPONSE_CANCEL);

    if (vector_venta[*ventas].cantidad != 0) {
        gtk_widget_destroy(cancelar);
    }

    cant = gtk_spin_button_new_with_range(1,CANTMAX,1);
    gtk_box_pack_start(GTK_BOX(vbox), cant, false, false, 0);

    g_object_set_data(G_OBJECT(boton), "seleccion", elegir);
    g_object_set_data(G_OBJECT(boton), "spin", cant);
    g_object_set_data(G_OBJECT(confirmar), "dialog", dialog);

    g_signal_connect(boton, "clicked", G_CALLBACK(Carrito),dialog);
    g_signal_connect(confirmar, "clicked", G_CALLBACK(TerminarVenta),dialog);


    gtk_container_add(GTK_CONTAINER(scroll), arbol);
    gtk_box_pack_start(GTK_BOX(vbox), boton, false, false, 0);

    if (vector_venta[*ventas].cantidad != 0)
        gtk_box_pack_start(vbox,confirmar,false,false,0);

    gtk_widget_show_all(dialog);

    gint respuesta = gtk_dialog_run(GTK_DIALOG(dialog));

    if (respuesta == GTK_RESPONSE_CANCEL)
        gtk_widget_destroy(dialog);

    gtk_widget_destroy(dialog);
}

void RealizarVenta(GtkButton *boton, gpointer data) {
    GtkTreeSelection *datos = (GtkTreeSelection *)data;
    GtkTreeModel *modelo;
    GtkTreeIter i;

    if (gtk_tree_selection_get_selected(datos, &modelo, &i)) {
        gtk_tree_model_get(modelo, &i, 0, &codigo_v, -1);

        GtkWidget *dialog = gtk_widget_get_toplevel(GTK_WIDGET(boton));
        gtk_widget_destroy(dialog);
        ArbolProductos();
    }
}

void SeleccionarCaja(void) {
    GtkWidget *dialog = gtk_dialog_new_with_buttons("Seleccionar Caja",
                                                   GTK_WINDOW(ventana),
                                                   GTK_DIALOG_MODAL,
                                                   "Aceptar",
                                                   GTK_RESPONSE_ACCEPT,
                                                   "Cancelar",
                                                   GTK_RESPONSE_CANCEL,
                                                   NULL);

    GtkWidget *combo = gtk_combo_box_text_new();
    for (int i = 0; i < *cajas; i++) {
        char caja[10];
        snprintf(caja, sizeof(caja), "%d", vector_caja[i].numero_c);

        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), caja);
    }
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);

    GtkWidget *contenido = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_box_pack_start(GTK_BOX(contenido), combo, true,true, 0);

    gtk_widget_show_all(dialog);
    gint respuesta = gtk_dialog_run(GTK_DIALOG(dialog));

    if (respuesta == GTK_RESPONSE_ACCEPT) {
        int num_caja = gtk_combo_box_get_active(GTK_COMBO_BOX(combo));
        if (num_caja >= 0 && num_caja < *cajas) {
            vector_venta[*ventas].caja = vector_caja[num_caja].numero_c;
            printf("Caja seleccionada: %d\n",vector_venta[*ventas].caja);
            numcaja = false;
        }
    }
    else
        numcaja = true;

    gtk_widget_destroy(dialog);
}

void RegistroVenta2(GtkNotebook *notebook,PangoFontDescription *fuente){
    SeleccionarCaja();
    if (!numcaja){
        GtkTreeIter iter;
        GtkCellRenderer *renderizado;
        GtkTreeViewColumn *columnas;
        GtkTreeSelection *elegir;
        GtkWidget *boton = gtk_button_new_with_label("Seleccionar Cliente");

        // josue: todo esto es para ver los datos del cliente en el tree (arbol)

        GtkWidget *dialog = gtk_dialog_new_with_buttons("Seleccionar Clientes en el Sistema",
                                             GTK_WINDOW(ventana),
                                             GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
                                             "Cancelar",
                                             GTK_RESPONSE_CANCEL,
                                             NULL);

        GtkWidget *contenido = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
        GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
        gtk_container_add(GTK_CONTAINER(contenido), vbox);
        GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
        gtk_widget_set_size_request(scroll,400,200);
        gtk_box_pack_start(GTK_BOX(vbox), scroll, TRUE, TRUE, 0);

        GtkWidget *arbol = gtk_tree_view_new();

        GtkWidget *almacen = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING,G_TYPE_LONG);

        for (int i = 0; i < *cont_c; i++) {
            gtk_list_store_append(almacen, &iter);
            gtk_list_store_set(almacen, &iter,0,vector_cli[i].codigo,1,vector_cli[i].nombre,
                               2,vector_cli[i].apellido,3,vector_cli[i].cedula,-1);
        }

        gtk_tree_view_set_model(GTK_TREE_VIEW(arbol), GTK_TREE_MODEL(almacen));

        renderizado = gtk_cell_renderer_text_new();
        columnas = gtk_tree_view_column_new_with_attributes("Codigo", renderizado, "text", 0, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(arbol), columnas);

        renderizado = gtk_cell_renderer_text_new();
        columnas = gtk_tree_view_column_new_with_attributes("Nombre", renderizado, "text", 1, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(arbol), columnas);

        renderizado = gtk_cell_renderer_text_new();
        columnas = gtk_tree_view_column_new_with_attributes("Apellido", renderizado, "text", 2, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(arbol), columnas);

        renderizado = gtk_cell_renderer_text_new();
        columnas = gtk_tree_view_column_new_with_attributes("Cedula", renderizado, "text", 3, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(arbol), columnas);

        gtk_container_add(GTK_CONTAINER(scroll), arbol);
        GtkWidget *mensaje = gtk_label_new("*Si el cliente no esta registrado en el sistema debera ingresarlo manualmente en Agregar Clientes");
        gtk_box_pack_start(GTK_BOX(vbox), mensaje, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(vbox), boton, FALSE, FALSE, 0);

        elegir = gtk_tree_view_get_selection(GTK_TREE_VIEW(arbol));

        g_signal_connect(boton, "clicked", G_CALLBACK(RealizarVenta), elegir);

        GdkRGBA color;
        gdk_rgba_parse(&color, "red");
        gtk_widget_override_color(mensaje, GTK_STATE_FLAG_NORMAL, &color);

        // josue: explicarle al resto como funciona esto

        gtk_widget_show_all(dialog);

        gint response = gtk_dialog_run(GTK_DIALOG(dialog));

        gtk_widget_destroy(dialog);
    }
}

void Venta (GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");

    if (hayproductos && haycaja && hayclientes){
        RegistroVenta2(notebook,fuente);
    }
    else
        MensajeError(boton,"CAMPOS FALTANTES PARA INGRESAR ALGUNA VENTA");

}

void CompNombre (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 50){
        MensajeError(boton,"NOMBRE INCORRECTO O NULO");
        modificacion = false;
    }
    else{
        int longitud = strlen(texto);
        if (ComprobarEspacio(texto,longitud) == false || HayDigito(texto,longitud) == false){
            MensajeError(boton,"EL NOMBRE NO PUEDE CONTENER ESPACIOS EN BLANCO");
            modificacion = false;
        }
        else
            strcpy(temp_nombre,texto);
    }
}

void CompApellido (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 60){
        MensajeError(boton,"APELLIDO INCORRECTO O NULO");
        modificacion = false;
    }
    else{
        int longitud = strlen(texto);
        if (ComprobarEspacio(texto,longitud) == false || HayDigito(texto,longitud) == false){
            MensajeError(boton,"EL APELLIDO NO PUEDE CONTENER ESPACIOS EN BLANCO");
            modificacion = false;
        }
        else
            strcpy(temp_direccion,texto);
    }
}

void CompCodigo (GtkButton *boton, gpointer data){
   const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    modificacion = true;
    if (texto == NULL || strlen(texto) > 10){
        MensajeError(boton,"CODIGO INCORRECTO O NULO");
        modificacion = false;
    }
    else{
        int longitud = strlen(texto);
        if (ComprobarEspacio(texto,longitud) == false || HayLetra(texto,longitud) == false){
            MensajeError(boton,"EL CODIGO NO PUEDE CONTENER ESPACIOS EN BLANCO O LETRAS");
            modificacion = false;
        }
        else{
            int cant = atoi(texto);
            if (cant <= 0 || cant > *ventas){
                MensajeError(boton,"CODIGO INEXISTENTE");
                modificacion = false;
            }
            else
                temp_cant = cant;
        }
    }
}


void ActualizarVentas (const char *nombre,VE *vec){
    FILE *binario = fopen(nombre, "wb");
    if (binario == NULL)
        printf("no se pudo abrir el fichero\n");
    else{
        for (int i = 0; i < *ventas; i++){
            fwrite(&vec[i], sizeof(VE), 1, binario);
        }
        fclose(binario);
    }
}

void EfectuarModificacion (GtkButton* boton){
    if (modificacion){
        int pos = temp_cant - 1;
        system ("pause");
        strcpy(vector_venta[pos].nombre,temp_nombre);
        strcpy(vector_venta[pos].apellido,temp_direccion);
        ActualizarVentas("ventas.dat",vector_venta);
        MensajeExito(boton,"MODIFICACION EXITOSA");
    }
}

void ModificarVenta2(GtkNotebook *notebook,PangoFontDescription* fuente){
    if (nt[19]){
        GtkWidget *grid = gtk_grid_new();
        GtkWidget *titulo = gtk_label_new("MODIFICAR VENTAS");
        GtkWidget *codigo = gtk_label_new("INGRESE EL CODIGO DE LA VENTA A MODIFICAR");
        GtkWidget *nombre = gtk_label_new("INGRESE EL NOMBRE A MODIFICAR");
        GtkWidget *apellido = gtk_label_new("INGRESE EL APELLIDO A MODIFICAR");
        GtkWidget *entry = gtk_entry_new();
        GtkWidget *entry2 = gtk_entry_new();
        GtkWidget *entry3 = gtk_entry_new();
        GtkWidget *boton = gtk_button_new_with_label("CONFIRMAR");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(titulo,fuente);
        pango_font_description_set_size(fuente, EstablecerFuente(2) * PANGO_SCALE);
        gtk_widget_modify_font(codigo,fuente);
        gtk_widget_modify_font(nombre,fuente);
        gtk_widget_modify_font(apellido,fuente);

        gtk_grid_attach(grid,titulo,0,0,1,1);
        gtk_grid_attach(grid,codigo,0,1,1,1);
        gtk_grid_attach(grid,entry,0,2,1,1);
        gtk_grid_attach(grid,nombre,0,3,1,1);
        gtk_grid_attach(grid,entry2,0,4,1,1);
        gtk_grid_attach(grid,apellido,0,5,1,1);
        gtk_grid_attach(grid,entry3,0,6,1,1);
        gtk_grid_attach(grid,boton,0,7,1,1);
        gtk_grid_attach(grid,regreso,0,8,1,1);


        g_signal_connect(boton,"clicked",G_CALLBACK(CompCodigo),entry);
        g_signal_connect(boton,"clicked",G_CALLBACK(CompNombre),entry2);
        g_signal_connect(boton,"clicked",G_CALLBACK(CompApellido),entry3);
        g_signal_connect(boton,"clicked",G_CALLBACK(EfectuarModificacion),NULL);

        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);

        gtk_widget_set_halign(grid,GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(grid,20);

        gtk_notebook_append_page(notebook,grid,gtk_label_new("MODIFICAR VENTAS"));
        gtk_widget_show_all(grid);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[19] = false;
    }
}

bool ProductoEliminado(int num,PROD vec []){
    for (int i = 0; i < *cont;i++){
        if (num == vec[i].codigo)
            return true;
    }
    return false;
}

void Devolucion(PV prod[], PROD vec[], int codigo, int cant){
    for (int i = 0; i < *cont; i++) {
        if (codigo == vec[i].codigo) {
            vec[i].cantidad += cant;
            break;
        }
    }
    ActualizarProductos("productos.txt", vec);
}

void ReducirVenta(VE vec [],int pos){
    int num;

    for (int j = 0; j < vec[pos].cantidad; j++) {
        int codigo = vec[pos].productos[j].codigo;
        int cant = vec[pos].productos[j].cantidad;

        if (ProductoEliminado(codigo, vector_prod) == true) {
            Devolucion(vec[pos].productos, vector_prod,codigo,cant);
        }
    }

    if (pos == *ventas - 1) {
        (*ventas)--;
    }
    else{
        for (int i = pos; i < *ventas - 1; i++) {
            vec[i] = vec[i + 1];
            vec[i].codigo--;
        }
        (*ventas)--;
    }
}


void ModificarVenta (GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");

    if (hayventa)
        ModificarVenta2(notebook,fuente);
    else
        MensajeError(boton,"DEBE REGISTRAR VENTAS ANTES DE PODER MODIFICARLAS");
}

void EliminacionVenta (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (texto == NULL || strlen(texto) > 10)
        MensajeError(boton,"CODIGO INCORRECTO O NULO");
    else{
        int longitud = strlen(texto);
        if (ComprobarEspacio(texto,longitud) == false || HayLetra(texto,longitud) == false)
            MensajeError(boton,"EL CODIGO NO PUEDE CONTENER ESPACIOS EN BLANCO O LETRAS");
        else{
            if (*ventas == 0){
                MensajeError(boton,"USTED HA ELIMINADO TODAS LAS VENTAS, INGRESE NUEVAMENTE PARA EMPLEAR ESTA FUNCION");
                hayventa = false;
            }
            else{
                int cant = atoi(texto);
                if (cant <= 0 || cant > *ventas)
                    MensajeError(boton,"CODIGO INEXISTENTE");
                else{
                    ReducirVenta(vector_venta,cant-1);
                    AlterarGlobal("cont_ventas.txt",ventas);
                    ActualizarVentas("ventas.dat",vector_venta);
                    MensajeExito(boton,"VENTA ELIMINADA");
                }
            }
        }
    }
}

void EliminarVenta2(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[23]){
        GtkWidget *grid = gtk_grid_new();
        GtkWidget *titulo = gtk_label_new("ELIMINAR VENTAS");
        GtkWidget *codigo = gtk_label_new("DIGITE EL CODIGO DE LA VENTA A ELIMINAR");
        GtkWidget *entry = gtk_entry_new();
        GtkWidget *boton = gtk_button_new_with_label("CONFIRMAR");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        gtk_grid_attach(grid,titulo,0,0,1,1);
        gtk_grid_attach(grid,codigo,0,1,1,1);
        gtk_grid_attach(grid,entry,0,2,1,1);
        gtk_grid_attach(grid,boton,0,3,1,1);
        gtk_grid_attach(grid,regreso,0,4,1,1);

        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(titulo,fuente);
        pango_font_description_set_size(fuente, EstablecerFuente(2) * PANGO_SCALE);
        gtk_widget_modify_font(codigo,fuente);

        g_signal_connect(boton,"clicked",G_CALLBACK(EliminacionVenta),entry);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);
        gtk_grid_set_row_spacing(grid,20);
        gtk_widget_set_halign(grid,GTK_ALIGN_CENTER);


        gtk_notebook_append_page(notebook,grid,gtk_label_new("ELIMINAR VENTAS"));
        gtk_widget_show_all(grid);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[23] =false;
    }
}

void EliminarVenta(GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");

    if (hayventa)
        EliminarVenta2(notebook,fuente);
    else
        MensajeError(boton,"DEBE REGISTRAR VENTAS ANTES DE PODER ELIMINARLAS");

}

void BubbleSort(int cajas [],int dim){
    for (int i = 0; i < dim;i++){
        for (int j = 0; j < dim - 1;j++){
            if (cajas[j] > cajas[j+1]){
                aux = cajas[j];
                cajas[j] = cajas[j+1];
                cajas[j+1] = aux;
            }
        }
    }
}

void GenerarReporte(int mes,int caja){
    GtkWidget *dialog = gtk_dialog_new_with_buttons("Ventas Mensuales de Cajas",
                                                   GTK_WINDOW(ventana),
                                                   GTK_DIALOG_MODAL,
                                                   "Aceptar",
                                                   GTK_RESPONSE_ACCEPT,
                                                   "Cancelar",
                                                   GTK_RESPONSE_CANCEL,
                                                   NULL);
    GtkWidget *scroll = gtk_scrolled_window_new(NULL,NULL);
    gtk_widget_set_size_request(scroll,280,400);

    GtkWidget *texto = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(texto), false);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(texto), false);

    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(texto));

    PangoFontDescription *fuentes = pango_font_description_from_string("Comic Sans Ms 12");
    gtk_widget_override_font(texto, fuentes);
    pango_font_description_free(fuentes);


    for (int i = 0; i < *ventas; i++) {
        if (vector_venta[i].caja == caja && vector_venta[i].mes == mes) {
            char elemento[5000];
            char temp[1000];
            snprintf(elemento, sizeof(elemento),
                     "===============================\n"
                     "Codigo de la Venta: %d\n"
                     "Nombre: %s\n"
                     "Apellido: %s\n"
                     "Cedula: %ld\n"
                     "Caja: %d\n"
                     "Cantidad de Productos: %d\n"
                     "Fecha: %d/%d\n"
                     "Productos:\n",
                     vector_venta[i].codigo,
                     vector_venta[i].nombre,
                     vector_venta[i].apellido,
                     vector_venta[i].cedula,
                     vector_venta[i].caja,
                     vector_venta[i].cantidad,
                     vector_venta[i].dia,
                     vector_venta[i].mes);
            for (int j = 0; j < vector_venta[i].cantidad; j++) {
                snprintf(temp, sizeof(temp),
                         "\n"
                         "Codigo Producto: %d\n"
                         "Nombre: %s\n"
                         "Cantidad: %d\n"
                         "Precio Unitario (Bs): %.2f\n"
                         "Total en Bolivares: %.2f\n"
                         "Total en Dolares: %.2f\n"
                         "Total en Euros: %.2f\n"
                         "Total en Pesos: %.2f\n",
                         vector_venta[i].productos[j].codigo,
                         vector_venta[i].productos[j].nombre,
                         vector_venta[i].productos[j].cantidad,
                         vector_venta[i].productos[j].precio_u,
                         vector_venta[i].productos[j].bolivares,
                         vector_venta[i].productos[j].dolares,
                         vector_venta[i].productos[j].euros,
                         vector_venta[i].productos[j].pesos);
                strcat(elemento, temp);
            }
            gtk_text_buffer_insert_at_cursor(buffer, elemento, -1);
        }
    }
    gtk_container_add(GTK_CONTAINER(scroll), texto);
    GtkWidget *productos = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_container_add(GTK_CONTAINER(productos), scroll);

    gtk_widget_show_all(dialog);

    gtk_dialog_run(GTK_DIALOG(dialog));

    gtk_widget_destroy(dialog);
}

void VentaDiaria(int dia,int caja, int mes){

    GtkWidget *dialog = gtk_dialog_new_with_buttons("Ventas Diarias de Cajas",
                                                   GTK_WINDOW(ventana),
                                                   GTK_DIALOG_MODAL,
                                                   NULL);
    GtkWidget *scroll = gtk_scrolled_window_new(NULL,NULL);
    gtk_widget_set_size_request(scroll,280,400);

    GtkWidget *texto = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(texto), false);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(texto), false);

    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(texto));

    PangoFontDescription *fuentes = pango_font_description_from_string("Comic Sans Ms 12");
    gtk_widget_override_font(texto, fuentes);
    pango_font_description_free(fuentes);

    for (int i = 0; i < *ventas; i++) {
        if (vector_venta[i].dia == dia && vector_venta[i].caja == caja && vector_venta[i].mes == mes) {
            char elemento[5000];
            char temp[1000];
            snprintf(elemento, sizeof(elemento),
                     "===============================\n"
                     "Codigo de la Venta: %d\n"
                     "Nombre: %s\n"
                     "Apellido: %s\n"
                     "Cedula: %ld\n"
                     "Caja: %d\n"
                     "Cantidad de Productos: %d\n"
                     "Fecha: %d/%d\n"
                     "Productos:\n",
                     vector_venta[i].codigo,
                     vector_venta[i].nombre,
                     vector_venta[i].apellido,
                     vector_venta[i].cedula,
                     vector_venta[i].caja,
                     vector_venta[i].cantidad,
                     vector_venta[i].dia,
                     vector_venta[i].mes);
            for (int j = 0; j < vector_venta[i].cantidad; j++) {
                snprintf(temp, sizeof(temp),
                         "\n"
                         "Codigo Producto: %d\n"
                         "Nombre: %s\n"
                         "Cantidad: %d\n"
                         "Precio Unitario (Bs): %.2f\n"
                         "Total en Bolivares: %.2f\n"
                         "Total en Dolares: %.2f\n"
                         "Total en Euros: %.2f\n"
                         "Total en Pesos: %.2f\n",
                         vector_venta[i].productos[j].codigo,
                         vector_venta[i].productos[j].nombre,
                         vector_venta[i].productos[j].cantidad,
                         vector_venta[i].productos[j].precio_u,
                         vector_venta[i].productos[j].bolivares,
                         vector_venta[i].productos[j].dolares,
                         vector_venta[i].productos[j].euros,
                         vector_venta[i].productos[j].pesos);
                strcat(elemento, temp);
            }
            gtk_text_buffer_insert_at_cursor(buffer, elemento, -1);
        }
    }
    gtk_container_add(GTK_CONTAINER(scroll), texto);
    GtkWidget *productos = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_container_add(GTK_CONTAINER(productos), scroll);

    gtk_widget_show_all(dialog);
    gtk_dialog_run(GTK_DIALOG(dialog));

    gtk_widget_destroy(dialog);
}

void ReporteDiario(int dia, int mes){
    GtkWidget *dialog = gtk_dialog_new_with_buttons("Ventas Diarias",
                                                   GTK_WINDOW(ventana),
                                                   GTK_DIALOG_MODAL,
                                                   NULL);
    GtkWidget *scroll = gtk_scrolled_window_new(NULL,NULL);
    gtk_widget_set_size_request(scroll,280,400);

    GtkWidget *texto = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(texto), false);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(texto), false);

    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(texto));

    PangoFontDescription *fuentes = pango_font_description_from_string("Comic Sans Ms 12");
    gtk_widget_override_font(texto, fuentes);
    pango_font_description_free(fuentes);
    float totalidad [4];

    for (int i = 0; i < 4;i++){
        totalidad[i] = 0;
    }
    for (int i = 0; i < *ventas; i++) {
        if (vector_venta[i].dia == dia && vector_venta[i].mes == mes) {
            char elemento[5000];
            char temp[1000];
            snprintf(elemento, sizeof(elemento),
                     "===============================\n"
                     "Codigo de la Venta: %d\n"
                     "Nombre: %s\n"
                     "Apellido: %s\n"
                     "Cedula: %ld\n"
                     "Caja: %d\n"
                     "Cantidad de Productos: %d\n"
                     "Fecha: %d/%d\n"
                     "Productos:\n",
                     vector_venta[i].codigo,
                     vector_venta[i].nombre,
                     vector_venta[i].apellido,
                     vector_venta[i].cedula,
                     vector_venta[i].caja,
                     vector_venta[i].cantidad,
                     vector_venta[i].dia,
                     vector_venta[i].mes);
            for (int j = 0; j < vector_venta[i].cantidad; j++) {
                snprintf(temp, sizeof(temp),
                         "\n"
                         "Codigo Producto: %d\n"
                         "Nombre: %s\n"
                         "Cantidad: %d\n"
                         "Precio Unitario (Bs): %.2f\n"
                         "Total en Bolivares: %.2f\n"
                         "Total en Dolares: %.2f\n"
                         "Total en Euros: %.2f\n"
                         "Total en Pesos: %.2f\n",
                         vector_venta[i].productos[j].codigo,
                         vector_venta[i].productos[j].nombre,
                         vector_venta[i].productos[j].cantidad,
                         vector_venta[i].productos[j].precio_u,
                         vector_venta[i].productos[j].bolivares,
                         vector_venta[i].productos[j].dolares,
                         vector_venta[i].productos[j].euros,
                         vector_venta[i].productos[j].pesos);
                         totalidad[0] += vector_venta[i].productos[j].bolivares;
                         totalidad[1] += vector_venta[i].productos[j].dolares;
                         totalidad[2] += vector_venta[i].productos[j].euros;
                         totalidad[3] += vector_venta[i].productos[j].pesos;
                strcat(elemento, temp);
            }
            gtk_text_buffer_insert_at_cursor(buffer, elemento, -1);
        }
    }
    gtk_container_add(GTK_CONTAINER(scroll), texto);
    GtkWidget *productos = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_container_add(GTK_CONTAINER(productos), scroll);

    gtk_widget_show_all(dialog);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
    GenerarTotalidad(totalidad);
}

void SolicitarDia (int num_caja, int mes){
    caja = false;
    GtkWidget *dialog = gtk_dialog_new_with_buttons("Ventas Diarias de Cajas",
                                                   GTK_WINDOW(ventana),
                                                   GTK_DIALOG_MODAL,
                                                   "Aceptar",
                                                   GTK_RESPONSE_ACCEPT,
                                                   "Cancelar",
                                                   GTK_RESPONSE_CANCEL,
                                                   NULL);

    GtkWidget *combo = gtk_combo_box_text_new();

    int dias [31];
    int num_dias = 0;
    int diaobtenido;

    for (int i = 0; i < *ventas; i++) {
        int dia = vector_venta[i].dia;
        bool existe = false;

        for (int j = 0; j < num_dias; j++) {
            if (dias[j] == dia) {
                existe = true;
                break;
            }
        }
        if (!existe){
            dias[num_dias] = dia;
            num_dias++;
        }
    }

    BubbleSort(dias,num_dias);

    for (int i = 0; i < num_dias; i++) {
        char almacenar [20];
        snprintf(almacenar, sizeof(almacenar),"Dia: %d",dias[i]);

        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo),almacenar);
    }

    gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);

    GtkWidget *contenido = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_box_pack_start(GTK_BOX(contenido), combo, true,true, 0);

    gtk_widget_show_all(dialog);
    gint respuesta = gtk_dialog_run(GTK_DIALOG(dialog));

    int dia_venta;

    bool seleccion = false;
    if (respuesta == GTK_RESPONSE_ACCEPT) {
        diaobtenido = gtk_combo_box_get_active(GTK_COMBO_BOX(combo));
        if (diaobtenido >= 0 && diaobtenido < num_dias){
            dia_venta = dias[diaobtenido];
            seleccion = true;
        }
    }
    gtk_widget_destroy(dialog);

    if (seleccion){
        if (num_caja == 0)
            ReporteDiario(dia_venta,mes);
        else
            VentaDiaria (dia_venta,num_caja,mes);
    }

}

void MesesCaja(int n_caja, int param){
    if (caja){
        caja = false;
        GtkWidget *dialog = gtk_dialog_new_with_buttons("Ventas Mensuales de Cajas",
                                                        GTK_WINDOW(ventana),
                                                        GTK_DIALOG_MODAL,
                                                        "Aceptar",
                                                        GTK_RESPONSE_ACCEPT,
                                                        "Cancelar",
                                                        GTK_RESPONSE_CANCEL,
                                                        NULL);
        GtkWidget *combo = gtk_combo_box_text_new();

        int meses[12];
        int num_meses = 0;
        int mesobtenido;

        for (int i = 0; i < *ventas; i++) {
            int mes = vector_venta[i].mes;
            bool existe = false;

            for (int j = 0; j < num_meses; j++) {
                if (meses[j] == mes) {
                    existe = true;
                    break;
                }
            }
            if (!existe) {
                meses[num_meses] = mes;
                num_meses++;
            }
        }

        BubbleSort(meses, num_meses);

        for (int i = 0; i < num_meses; i++) {
            char almacenar[20];
            snprintf(almacenar, sizeof(almacenar), "Mes: %d", meses[i]);
            gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), almacenar);
        }

        gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);

        GtkWidget *contenido = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
        gtk_box_pack_start(GTK_BOX(contenido), combo, TRUE, TRUE, 0);

        gtk_widget_show_all(dialog);
        gint respuesta = gtk_dialog_run(GTK_DIALOG(dialog));

        int mes_venta;
        bool seleccion = false;

        if (respuesta == GTK_RESPONSE_ACCEPT) {
            mesobtenido = gtk_combo_box_get_active(GTK_COMBO_BOX(combo));
            if (mesobtenido >= 0 && mesobtenido < num_meses) {
                mes_venta = meses[mesobtenido];
                seleccion = true;
            }
        }

        gtk_widget_destroy(dialog);

        if (seleccion) {
            if (param == 1) {
                SolicitarDia(n_caja, mes_venta);
            }
            else {
                GenerarReporte(mes_venta, n_caja);
            }
        }
    }
}

void MensualCaja (GtkButton* boton, gpointer data){
    int num_caja;
    caja = true;
    int valor = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(boton), "param"));

    GtkWidget *dialog = gtk_dialog_new_with_buttons("Ventas de Cajas",
                                                   GTK_WINDOW(ventana),
                                                   GTK_DIALOG_MODAL,
                                                   "Aceptar",
                                                   GTK_RESPONSE_ACCEPT,
                                                   "Cancelar",
                                                   GTK_RESPONSE_CANCEL,
                                                   NULL);

    GtkWidget *combo = gtk_combo_box_text_new();

    int cajas [CAJAS];
    int num_cajas = 0;
    int n_caja;

    for (int i = 0; i < *ventas; i++) {
        int c = vector_venta[i].caja;
        bool existe = false;

        for (int j = 0; j < num_cajas; j++) {
            if (cajas[j] == c) {
                existe = true;
                break;
            }
        }
        if (!existe){
            cajas[num_cajas] = c;
            num_cajas++;
        }
    }

    BubbleSort(cajas,num_cajas);

    for (int i = 0; i < num_cajas; i++) {
        char almacenar [20];
        snprintf(almacenar, sizeof(almacenar),"Caja: %d",cajas[i]);

        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo),almacenar);
    }

    gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);

    GtkWidget *contenido = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_box_pack_start(GTK_BOX(contenido), combo, true,true, 0);

    gtk_widget_show_all(dialog);
    gint respuesta = gtk_dialog_run(GTK_DIALOG(dialog));
    bool seleccion;
    if (respuesta == GTK_RESPONSE_ACCEPT) {
        num_caja = gtk_combo_box_get_active(GTK_COMBO_BOX(combo));
        if (num_caja >= 0 && num_caja < num_cajas){
            n_caja = cajas[num_caja];
            seleccion = true;
        }
    }

    gtk_widget_destroy(dialog);

    if (valor == 1 && seleccion == true)
        MesesCaja(n_caja,valor);
    if (seleccion)
        MesesCaja(n_caja,0);
}

void GenerarTotalidad (float total []){
    GtkWidget *dialog = gtk_dialog_new_with_buttons("Totalidad de Ventas",
                                                   GTK_WINDOW(ventana),
                                                   GTK_DIALOG_MODAL,
                                                   "Aceptar",
                                                   GTK_RESPONSE_ACCEPT,
                                                   NULL);
    GtkWidget *scroll = gtk_scrolled_window_new(NULL,NULL);
    gtk_widget_set_size_request(scroll,320,220);

    GtkWidget *texto = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(texto), false);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(texto), false);

    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(texto));

    PangoFontDescription *fuentes = pango_font_description_from_string("Arial Bold 24");
    gtk_widget_override_font(texto, fuentes);
    pango_font_description_free(fuentes);

    char elemento [500];
    snprintf(elemento, sizeof(elemento),
                 "TOTALIDADES\n"
                 "%.2f Bolivares\n"
                 "%.2f Dolares\n"
                 "%.2f Euros\n"
                 "%.2f Pesos\n",
                 total[0],total[1],total[2],total[3]);
    gtk_text_buffer_insert_at_cursor(buffer, elemento, -1);

    gtk_container_add(GTK_CONTAINER(scroll), texto);
    GtkWidget *productos = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_container_add(GTK_CONTAINER(productos), scroll);

    gtk_widget_show_all(dialog);

    gtk_dialog_run(GTK_DIALOG(dialog));

    gtk_widget_destroy(dialog);

}

void MostrarMes (int mes){
    GtkWidget *dialog = gtk_dialog_new_with_buttons("Ventas Mensuales",
                                                   GTK_WINDOW(ventana),
                                                   GTK_DIALOG_MODAL,
                                                   "Aceptar",
                                                   GTK_RESPONSE_ACCEPT,
                                                   "Cancelar",
                                                   GTK_RESPONSE_CANCEL,
                                                   NULL);
    GtkWidget *scroll = gtk_scrolled_window_new(NULL,NULL);
    gtk_widget_set_size_request(scroll,280,400);

    GtkWidget *texto = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(texto), false);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(texto), false);

    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(texto));

    PangoFontDescription *fuentes = pango_font_description_from_string("Comic Sans Ms 12");
    gtk_widget_override_font(texto, fuentes);
    pango_font_description_free(fuentes);

    float totalidad [4];
    for (int i = 0; i < 4;i++){
        totalidad[i] = 0;
    }
    for (int i = 0; i < *ventas; i++) {
        if (vector_venta[i].mes == mes) {
            char elemento[5000];
            char temp[1000];
            snprintf(elemento, sizeof(elemento),
                     "===============================\n"
                     "Codigo de la Venta: %d\n"
                     "Nombre: %s\n"
                     "Apellido: %s\n"
                     "Cedula: %ld\n"
                     "Caja: %d\n"
                     "Cantidad de Productos: %d\n"
                     "Fecha: %d/%d\n"
                     "Productos:\n",
                     vector_venta[i].codigo,
                     vector_venta[i].nombre,
                     vector_venta[i].apellido,
                     vector_venta[i].cedula,
                     vector_venta[i].caja,
                     vector_venta[i].cantidad,
                     vector_venta[i].dia,
                     vector_venta[i].mes);
            for (int j = 0; j < vector_venta[i].cantidad; j++){
                snprintf(temp, sizeof(temp),
                         "\n"
                         "Codigo Producto: %d\n"
                         "Nombre: %s\n"
                         "Cantidad: %d\n"
                         "Precio Unitario (Bs): %.2f\n"
                         "Total en Bolivares: %.2f\n"
                         "Total en Dolares: %.2f\n"
                         "Total en Euros: %.2f\n"
                         "Total en Pesos: %.2f\n",
                         vector_venta[i].productos[j].codigo,
                         vector_venta[i].productos[j].nombre,
                         vector_venta[i].productos[j].cantidad,
                         vector_venta[i].productos[j].precio_u,
                         vector_venta[i].productos[j].bolivares,
                         vector_venta[i].productos[j].dolares,
                         vector_venta[i].productos[j].euros,
                         vector_venta[i].productos[j].pesos);
                strcat(elemento, temp);
                totalidad[0] += vector_venta[i].productos[j].bolivares;
                totalidad [1] += vector_venta[i].productos[j].dolares;
                totalidad [2] += vector_venta[i].productos[j].euros;
                totalidad [3] += vector_venta[i].productos[j].pesos;
            }
            gtk_text_buffer_insert_at_cursor(buffer, elemento, -1);
        }
    }
    gtk_container_add(GTK_CONTAINER(scroll), texto);
    GtkWidget *productos = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_container_add(GTK_CONTAINER(productos), scroll);

    gtk_widget_show_all(dialog);

    gtk_dialog_run(GTK_DIALOG(dialog));

    gtk_widget_destroy(dialog);
    GenerarTotalidad(totalidad);
}

void MensualGeneral (GtkButton *boton, gpointer data){
    int valor = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(boton), "param"));

    GtkWidget *dialog = gtk_dialog_new_with_buttons("Ventas Mensuales",
                                                   GTK_WINDOW(ventana),
                                                   GTK_DIALOG_MODAL,
                                                   "Aceptar",
                                                   GTK_RESPONSE_ACCEPT,
                                                   "Cancelar",
                                                   GTK_RESPONSE_CANCEL,
                                                   NULL);

    GtkWidget *combo = gtk_combo_box_text_new();

    int meses [12];
    int num_meses = 0;
    int mesobtenido;

    for (int i = 0; i < *ventas; i++) {
        int mes = vector_venta[i].mes;
        bool existe = false;

        for (int j = 0; j < num_meses; j++) {
            if (meses[j] == mes) {
                existe = true;
                break;
            }
        }
        if (!existe){
            meses[num_meses] = mes;
            num_meses++;
        }
    }

    BubbleSort(meses,num_meses);

    for (int i = 0; i < num_meses; i++) {
        char almacenar [20];
        snprintf(almacenar, sizeof(almacenar),"Mes: %d",meses[i]);

        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo),almacenar);
    }

    gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);

    GtkWidget *contenido = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_box_pack_start(GTK_BOX(contenido), combo, true,true, 0);

    gtk_widget_show_all(dialog);
    gint respuesta = gtk_dialog_run(GTK_DIALOG(dialog));
    int mes_venta;

    bool seleccion = false;
    if (respuesta == GTK_RESPONSE_ACCEPT) {
        mesobtenido = gtk_combo_box_get_active(GTK_COMBO_BOX(combo));
        if (mesobtenido >= 0 && mesobtenido < num_meses){
            mes_venta = meses[mesobtenido];
            seleccion = true;
        }
    }
    gtk_widget_destroy(dialog);

    if (seleccion == true){
        if (valor == 1)
            SolicitarDia(0,mes_venta);
        else
            MostrarMes(mes_venta);
    }
}

void ConsultarVentas2(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[20]){
        int param = 1;
        GtkWidget *grid = gtk_grid_new();
        GtkWidget *titulo = gtk_label_new("CONSULTAR VENTAS");
        GtkWidget *boton = gtk_button_new_with_label("CONSULTAS DIARIAS POR CAJA");
        GtkWidget *boton2 = gtk_button_new_with_label("CONSULTAS MENSUALES POR CAJA");
        GtkWidget *boton3 = gtk_button_new_with_label("VENTAS DIARIAS");
        GtkWidget *boton4 = gtk_button_new_with_label("VENTAS MENSUALES");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(titulo,fuente);
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        gtk_grid_attach(grid,titulo,0,0,1,1);
        gtk_grid_attach(grid,boton,0,1,1,1);
        gtk_grid_attach(grid,boton2,0,2,1,1);
        gtk_grid_attach(grid,boton3,0,3,1,1);
        gtk_grid_attach(grid,boton4,0,4,1,1);
        gtk_grid_attach(grid,regreso,0,5,1,1);

        g_object_set_data(G_OBJECT(boton),"param",GINT_TO_POINTER(param));
        g_object_set_data(G_OBJECT(boton3),"param",GINT_TO_POINTER(param));

        g_signal_connect(boton,"clicked",G_CALLBACK(MensualCaja),NULL);
        g_signal_connect(boton2,"clicked",G_CALLBACK(MensualCaja),NULL);
        g_signal_connect(boton3,"clicked",G_CALLBACK(MensualGeneral),NULL);
        g_signal_connect(boton4,"clicked",G_CALLBACK(MensualGeneral),NULL);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);
        gtk_widget_set_halign(grid,GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(grid,50);

        gtk_notebook_append_page(notebook,grid,gtk_label_new("CONSULTAR VENTAS"));
        gtk_widget_show_all(grid);

        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag+1);
        nt[20] = false;
    }
}

void ConsultarVentas (GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");

    if (hayventa)
        ConsultarVentas2(notebook,fuente);
    else
        MensajeError(boton,"DEBE REGISTRAR VENTAS ANTES DE PODER CONSULTARLAS");

}

void Ventas(GtkNotebook* notebook,PangoFontDescription* fuente){
    if (nt[6]){
        GtkWidget *grid_ven = gtk_grid_new();
        GtkWidget *texto = gtk_label_new("MENU VENTAS");
        GtkWidget *registrar = gtk_button_new_with_label("REGISTRAR VENTAS");
        GtkWidget *eliminar = gtk_button_new_with_label("ELIMINAR VENTAS");
        GtkWidget *modificar = gtk_button_new_with_label("MODIFICAR VENTAS");
        GtkWidget *consultar = gtk_button_new_with_label("CONSULTAR VENTAS");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(texto,fuente);

        gtk_grid_attach(GTK_GRID(grid_ven),texto,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_ven),registrar,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_ven),eliminar,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_ven),modificar,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_ven),consultar,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_ven),regreso,0,5,1,1);
        g_signal_connect(GTK_BUTTON(registrar),"clicked",G_CALLBACK(Venta),notebook);
        g_signal_connect(GTK_BUTTON(modificar),"clicked",G_CALLBACK(ModificarVenta),notebook);
        g_signal_connect(GTK_BUTTON(eliminar),"clicked",G_CALLBACK(EliminarVenta),notebook);
        g_signal_connect(GTK_BUTTON(consultar),"clicked",G_CALLBACK(ConsultarVentas),notebook);

        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);
        gtk_grid_set_row_spacing(grid_ven,40);
        gtk_widget_set_halign(grid_ven,GTK_ALIGN_CENTER);

        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_ven,gtk_label_new("VENTAS"));

        gtk_widget_show_all(grid_ven);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);

        nt[6] = false;
    }
}

void MenuVentas(GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    printf ("ACCESO A MENU VENTAS\n");

    Ventas(notebook,fuente);
}

// logica modulo 3 ventas

void GuardarFactura(const char *nombre,FA vec []){
    FILE *binario = fopen(nombre,"ab");
    if (binario == NULL){
        printf ("no se pudo abrir el fichero\n");
        gtk_main_quit();
    }
    else{
        fwrite(&vec[*cont_f], sizeof(FA), 1, binario);
        fclose (binario);
    }
}

bool VentaFacturada(int codigo){
    for (int i = 0; i < *cont_f; i++) {
        if (vector_fac[i].codigo_r == codigo) {
            return true;
        }
    }
    return false;
}

void GenerarFactura(int codigo){
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    char fecha [20];
    char hora [10];
    float acum [4];

    for (int i = 0; i< 4;i++){
        acum[i] = 0;
    }

    vector_fac[*cont_f].codigo_r = *cont_f + 1;

    if (*cont_f == 0)
        vector_fac[*cont_f].codigo_v = *cont_f + 1;
    else
        vector_fac[*cont_f].codigo_v = vector_fac[*cont_f - 1].codigo_v + 1;

    vector_fac[*cont_f].caja = vector_venta[codigo].caja;
    strcpy(vector_fac[*cont_f].nombre,vector_venta[codigo].nombre);
    strcpy(vector_fac[*cont_f].apellido,vector_venta[codigo].apellido);
    vector_fac[*cont_f].cedula = vector_venta[codigo].cedula;

    sprintf(fecha, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
    sprintf(hora, "%02d:%02d:%02d", tm.tm_hour, tm.tm_min, tm.tm_sec);
    strcpy(vector_fac[*cont_f].fecha,fecha);
    strcpy(vector_fac[*cont_f].hora,hora);

    int productos = vector_venta[codigo].cantidad;
    vector_fac[*cont_f].cantidad = productos;

    for (int i = 0; i < productos;i++){
        vector_fac[*cont_f].contenido[i].codigo = vector_venta[codigo].productos[i].codigo;
        strcpy(vector_fac[*cont_f].contenido[i].nombre,vector_venta[codigo].productos[i].nombre);
        vector_fac[*cont_f].contenido[i].cantidad = vector_venta[codigo].productos[i].cantidad;
        vector_fac[*cont_f].contenido[i].precio_u = vector_venta[codigo].productos[i].precio_u;
        vector_fac[*cont_f].contenido[i].bolivares = vector_venta[codigo].productos[i].bolivares;
        vector_fac[*cont_f].contenido[i].dolares = vector_venta[codigo].productos[i].dolares;
        vector_fac[*cont_f].contenido[i].euros = vector_venta[codigo].productos[i].euros;
        vector_fac[*cont_f].contenido[i].pesos = vector_venta[codigo].productos[i].pesos;

        acum[0] += vector_venta[codigo].productos[i].bolivares;
        acum[1] += vector_venta[codigo].productos[i].dolares;
        acum[2] += vector_venta[codigo].productos[i].euros;
        acum[3] += vector_venta[codigo].productos[i].pesos;
    }

    vector_fac[*cont_f].subtotal = acum[0];
    vector_fac[*cont_f].iva = acum[0] * IVA;
    vector_fac[*cont_f].total = vector_fac[codigo].subtotal + vector_fac[codigo].iva;
    vector_fac[*cont_f].dolar = (acum[1] * IVA) + acum[1];
    vector_fac[*cont_f].euro = (acum[2] * IVA) + acum[2];
    vector_fac[*cont_f].peso = (acum[3] * IVA) + acum[3];

    GuardarFactura("facturas.dat",vector_fac);
    (*cont_f)++;
    AlterarGlobal ("cont_fac.txt",cont_f);
    hayfactura = true;
}


void AlmacenarFactura(GtkButton *boton) {
    if (*ventas == *cont_f) {
        MensajeError(boton, "NO HAY VENTAS PARA REGISTRAR SU FACTURA");
    } else {
        GtkWidget *dialog = gtk_dialog_new_with_buttons("Ventas Faltantes Para Generarle Factura",
                                                        GTK_WINDOW(ventana),
                                                        GTK_DIALOG_MODAL,
                                                        "Aceptar",
                                                        GTK_RESPONSE_ACCEPT,
                                                        "Cancelar",
                                                        GTK_RESPONSE_CANCEL,
                                                        NULL);

        GtkWidget *combo = gtk_combo_box_text_new();

        for (int i = 0; i < *ventas; i++) {
            if (!VentaFacturada(vector_venta[i].codigo)) {
                char almacen[20];
                snprintf(almacen, sizeof(almacen), "Codigo de Venta: %d", vector_venta[i].codigo);
                gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), almacen);
                break;
            }
        }

        gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);

        GtkWidget *contenido = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
        gtk_box_pack_start(GTK_BOX(contenido), combo, true, true, 0);

        gtk_widget_show_all(dialog);
        gint respuesta = gtk_dialog_run(GTK_DIALOG(dialog));

        if (respuesta == GTK_RESPONSE_ACCEPT) {
            gchar *texto = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(combo));
            if (texto != NULL) {
                int codigo_v;
                if (sscanf(texto, "Codigo de Venta: %d", &codigo_v) == 1) {
                    int indice = -1;
                    for (int i = 0; i < *ventas; i++) {
                        if (vector_venta[i].codigo == codigo_v) {
                            indice = i;
                            break;
                        }
                    }
                    if (indice != -1) {
                        GenerarFactura(indice);
                        MensajeExito(boton, "FACTURA REGISTRADA EXITOSAMENTE");
                    }
                }
            }
        }
        gtk_widget_destroy(dialog);
    }
}

void ConsultarFactura (GtkButton *boton){
    if (hayfactura || *cont_f == 0){
        int valor = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(boton), "param"));

        GtkWidget *dialog = gtk_dialog_new_with_buttons("FACTURAS REGISTRADOS",
                                                        GTK_WINDOW(gtk_widget_get_toplevel(ventana)),
                                                        GTK_DIALOG_MODAL,
                                                        "Cerrar",
                                                        GTK_RESPONSE_CLOSE,
                                                        NULL);
        GtkWidget *scroll = gtk_scrolled_window_new(NULL,NULL);
        gtk_widget_set_size_request(scroll,600,650);

        GtkWidget *texto = gtk_text_view_new();
        gtk_text_view_set_editable(GTK_TEXT_VIEW(texto), FALSE);
        gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(texto), FALSE);

        GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(texto));

        PangoFontDescription *fuentes = pango_font_description_from_string("Comic Sans Ms 12");
        gtk_widget_override_font(texto, fuentes);
        pango_font_description_free(fuentes);
        char cajero [30];
        char nombre [30];
        if (valor == 1){
          for (int i = 0; i < *cont_f; i++){
            char elemento[10000];
            char temp[1000];
            snprintf(elemento, sizeof(elemento),
                     "\t\t\t\t\tSENIAT\n\t"
                     "\t\t\tRIF: J-123456789\n"
                     "\t\t\tHIPERMERCADO CACHAMAY\n"
                     "\t\t\tAV. Guayana Puerto Ordaz casa 5\n"
                     "\t\tUrb Unare Mza 3 CIUDAD GUAYANA\n"
                     "\t\t\t\tTLF:04140463588\n"
                     "Codigo de la Factura: %d\n"
                     "Caja: %d\n"
                     "Comprador: %s %s\n"
                     "Cedula: %ld\n"
                     "Cantidad de Productos: %d\n"
                     "Fecha: %s\t\t\t\t\tHora: %s\n"
                     "Productos:\n",
                     vector_fac[i].codigo_v,
                     vector_fac[i].caja,
                     vector_fac[i].nombre,
                     vector_fac[i].apellido,
                     vector_fac[i].cedula,
                     vector_fac[i].cantidad,
                     vector_fac[i].fecha,
                     vector_fac[i].hora);
                snprintf(temp, sizeof(temp),"---------------------------------------------------------------\n");
                strcat(elemento, temp);
            for (int j = 0; j < vector_fac[i].cantidad; j++) {
                snprintf(temp, sizeof(temp),
                         "[%d] * %.2f\t\t\t\t\t\t\tBs %.2f\n"
                         "%s %dU\n",
                         vector_fac[i].contenido[j].cantidad,
                         vector_fac[i].contenido[j].precio_u
                         ,vector_fac[i].contenido[j].bolivares
                         ,vector_fac[i].contenido[j].nombre,
                         vector_fac[i].contenido[j].cantidad);
                strcat(elemento, temp);
            }
            snprintf(temp, sizeof(temp),"---------------------------------------------------------------\n");
            strcat(elemento, temp);
            snprintf(temp, sizeof(temp),
                     "%IVA: \t\t\t\t\t\t\t\t16%\n"
                     "SUB-TOTAL: \t\t\t\t\t\t%.2fBs\n"
                     "IVA: \t\t\t\t\t\t\t%.2fBs\n"
                     "TOTAL A PAGAR: \t\t\t\t\t%.2f Bs\n"
                     "TOTAL EN DOLARES: \t\t\t\t%.2f\n"
                     "TOTAL EN EUROS: \t\t\t\t%.2f\n"
                     "TOTAL EN PESOS: \t\t\t\t\t%.2f\n\n\n\n\n",
                     vector_fac[i].subtotal,
                     vector_fac[i].iva,
                     vector_fac[i].total,
                     vector_fac[i].dolar,
                     vector_fac[i].euro,
                     vector_fac[i].peso);
            strcat(elemento, temp);
            gtk_text_buffer_insert_at_cursor(buffer, elemento, -1);
            }
            gtk_container_add(GTK_CONTAINER(scroll), texto);
            GtkWidget *productos = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
            gtk_container_add(GTK_CONTAINER(productos), scroll);

            gtk_widget_show_all(dialog);

            gtk_dialog_run(GTK_DIALOG(dialog));

            gtk_widget_destroy(dialog);
        }
        else if (valor == 2 &&(*cont_f >= 10)){
            for (int i = *cont_f -1; i >= *cont_f - 10;i--){
            char elemento[10000];
            char temp[1000];
            snprintf(elemento, sizeof(elemento),
                     "\t\t\t\t\tSENIAT\n\t"
                     "\t\t\tRIF: J-123456789\n"
                     "\t\t\tHIPERMERCADO CACHAMAY\n"
                     "\t\t\tAV. Guayana Puerto Ordaz casa 5\n"
                     "\t\tUrb Unare Mza 3 CIUDAD GUAYANA\n"
                     "\t\t\t\tTLF:04140463588\n"
                     "Codigo de la Factura: %d\n"
                     "Caja: %d\n"
                     "Comprador: %s %s\n"
                     "Cedula: %ld\n"
                     "Cantidad de Productos: %d\n"
                     "Fecha: %s\t\t\tHora: %s\n"
                     "Productos:\n",
                     vector_fac[i].codigo_v,
                     vector_fac[i].caja,
                     vector_fac[i].nombre,
                     vector_fac[i].apellido,
                     vector_fac[i].cedula,
                     vector_fac[i].cantidad,
                     vector_fac[i].fecha,
                     vector_fac[i].hora);
                snprintf(temp, sizeof(temp),"---------------------------------------------------------------\n");
                strcat(elemento, temp);
            for (int j = 0; j < vector_fac[i].cantidad; j++) {
                snprintf(temp, sizeof(temp),
                         "[%d] * %.2f\t\t\t\t\t\t\tBs %.2f\n"
                         "%s %dU\n",
                         vector_fac[i].contenido[j].cantidad,
                         vector_fac[i].contenido[j].precio_u
                         ,vector_fac[i].contenido[j].bolivares
                         ,vector_fac[i].contenido[j].nombre,
                         vector_fac[i].contenido[j].cantidad);
                strcat(elemento, temp);
            }
            snprintf(temp, sizeof(temp),"---------------------------------------------------------------\n");
            strcat(elemento, temp);
            snprintf(temp, sizeof(temp),
                     "%IVA: \t\t\t\t\t\t\t\t16%\n"
                     "SUB-TOTAL: \t\t\t\t\t\t%.2fBs\n"
                     "IVA: \t\t\t\t\t\t\t%.2fBs\n"
                     "TOTAL A PAGAR: \t\t\t\t\t%.2f Bs\n"
                     "TOTAL EN DOLARES: \t\t\t\t%.2f\n"
                     "TOTAL EN EUROS: \t\t\t\t%.2f\n"
                     "TOTAL EN PESOS: \t\t\t\t\t%.2f\n\n\n\n\n",
                     vector_fac[i].subtotal,
                     vector_fac[i].iva,
                     vector_fac[i].total,
                     vector_fac[i].dolar,
                     vector_fac[i].euro,
                     vector_fac[i].peso);
            strcat(elemento, temp);
            gtk_text_buffer_insert_at_cursor(buffer, elemento, -1);
            }
            gtk_container_add(GTK_CONTAINER(scroll), texto);
            GtkWidget *productos = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
            gtk_container_add(GTK_CONTAINER(productos), scroll);

            gtk_widget_show_all(dialog);

            gtk_dialog_run(GTK_DIALOG(dialog));

            gtk_widget_destroy(dialog);
        }
        else
            MensajeError(boton,"DEBEN HABER AL MENOS 10 FACTURAS REGISTRADAS PARA CONSULTAR LAS 10 ULTIMAS");
    }
    else
        MensajeError(boton,"DEBEN EXISTIR FACTURAS ANTES DE CONSULTARLAS");
}

void EliminarFactura2(FA vec [],int pos){
    if (pos == *cont_f){
        (*cont_f)--;
    }
    else{
        pos -= 1;
        for (int i = pos; i < *cont_f - 1;i++){
            vec[i].codigo_r -= 1;
            vec[i] = vec[i+1];
        }
        (*cont_f)--;
    }
}

void ActualizarFacturas (const char *nombre,FA vec []){
    FILE *binario = fopen(nombre, "wb");
    if (binario == NULL)
        printf("no se pudo abrir el fichero\n");
    else{
        for (int i = 0; i < *cont_f; i++){
            fwrite(&vec[i], sizeof(FA), 1, binario);
        }
        fclose(binario);
    }
}

void BorrarFactura (GtkButton* boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (*cont_f == 0){
        MensajeError(boton,"USTED HA BORRADO TODAS LAS FACTURAS");
        hayfactura = false;
    }
    else{
        if (strlen(texto) == 0 || texto == NULL){
            MensajeError(boton,"FACTURA NULA");
        }
        else{
            int longitud = strlen(texto);
            if (HayLetra(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false)
                MensajeError(boton,"CODIGO INCORRECTO");
            else{
                int num = atoi(texto);
                if (num <= 0 || num > *cont_f)
                    MensajeError(boton,"CODIGO INEXISTENTE");
                else{
                    EliminarFactura2(vector_fac,num);
                    AlterarGlobal("cont_fac.txt", cont_f);
                    ActualizarFacturas("facturas.dat", vector_fac);
                    MensajeExito(boton,"FACTURA ELIMINADA");
                }
            }
        }
    }
}

void Eliminacion2(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[29]){
        GtkWidget *titulo = gtk_label_new("ELIMINAR FACTURAS");
        GtkWidget *codigo = gtk_label_new("INGRESE EL CODIGO DE LA FACTURA A ELIMINAR");
        GtkWidget *entry = gtk_entry_new();
        GtkWidget *grid = gtk_grid_new();
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        GtkWidget *ok = gtk_button_new_with_label("CONFIRMAR");
        gtk_grid_attach(grid,titulo,0,0,1,1);
        gtk_grid_attach(grid,codigo,0,1,1,1);
        gtk_grid_attach(grid,entry,0,2,1,1);
        gtk_grid_attach(grid,ok,0,3,1,1);
        gtk_grid_attach(grid,regreso,0,4,1,1);


        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(titulo,fuente);
        pango_font_description_set_size(fuente, EstablecerFuente(2) * PANGO_SCALE);
        gtk_widget_modify_font(codigo,fuente);

        gtk_grid_set_row_spacing(grid,20);
        gtk_widget_set_halign(grid,GTK_ALIGN_CENTER);


        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(BorrarFactura),entry);
        gtk_notebook_append_page(notebook,grid,gtk_label_new("ELIMINAR FACTURAS"));
        gtk_widget_show_all(grid);

        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[29] = false;
    }
}

void EliminarFactura(GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    printf ("ACCESO A ELIMINAR FACTURAS\n");

    if (hayfactura)
        Eliminacion2(notebook,fuente);
    else
        MensajeError(boton,"DEBEN HABER FACTURAS ANTES DE ELIMINARLAS");
}

void CompFactura (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    modificacion = true;
    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 10){
        MensajeError(boton,"CODIGO INCORRECTO O NULO");
        modificacion = false;
    }
    else{
        int longitud = strlen(texto);
        if (ComprobarEspacio(texto,longitud) == false || HayLetra(texto,longitud) == false){
            MensajeError(boton,"EL NOMBRE NO PUEDE CONTENER ESPACIOS EN BLANCO");
            modificacion = false;
        }
        else{
            int num = atoi(texto);
            if (num <= 0 || num > *cont_f){
                MensajeError(boton,"CODIGO INEXISTENTE");
                modificacion = false;
            }
            else
                temp_cant = num - 1;
        }
    }
}

void ModificacionFactura (GtkButton *boton, gpointer data){
    if (modificacion){
        time_t t = (time(NULL));
        struct tm tm = *localtime(&t);
        char fecha[20];
        char hora [10];
        int pos = temp_cant;

        strcpy(vector_fac[pos].nombre,temp_nombre);
        strcpy(vector_fac[pos].apellido,temp_direccion);
        sprintf(fecha, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
        sprintf(hora, "%02d:%02d:%02d", tm.tm_hour, tm.tm_min, tm.tm_sec);
        strcpy(vector_fac[pos].fecha,fecha);
        strcpy(vector_fac[pos].hora,hora);

        ActualizarFacturas("facturas.dat",vector_fac);
        MensajeExito(boton,"MODIFICACION EXITOSA");
    }
}

void ModificarFactura2 (GtkNotebook *notebook, PangoFontDescription *fuente){
    if (nt[21]){
        GtkWidget *grid_cli = gtk_grid_new();
        GtkWidget *titulo = gtk_label_new("MODIFICAR FACTURAS");
        GtkWidget *codigo = gtk_label_new("CODIGO DE LA FACTURA A MODIFICAR");
        GtkWidget *nombre = gtk_label_new("INGRESE EL NOMBRE A MODIFICAR");
        GtkWidget *apellido = gtk_label_new("INGRESE EL APELLIDO A MODIFICAR");
        GtkWidget *e_codigo = gtk_entry_new();
        GtkWidget *e_nombre = gtk_entry_new();
        GtkWidget *e_apellido = gtk_entry_new();
        GtkWidget *ingresar = gtk_button_new_with_label("CONFIRMAR");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(titulo,fuente);
        pango_font_description_set_size(fuente, EstablecerFuente(3) * PANGO_SCALE);
        gtk_widget_modify_font(codigo,fuente);
        gtk_widget_modify_font(nombre,fuente);
        gtk_widget_modify_font(apellido,fuente);

        gtk_grid_attach(GTK_GRID(grid_cli),titulo,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),codigo,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),e_codigo,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),nombre,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),e_nombre,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),apellido,0,5,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),e_apellido,0,6,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),ingresar,0,7,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),regreso,0,8,1,1);


        g_signal_connect(ingresar,"clicked",G_CALLBACK(CompFactura),e_codigo);
        g_signal_connect(ingresar,"clicked",G_CALLBACK(CompNombre),e_nombre);
        g_signal_connect(ingresar,"clicked",G_CALLBACK(CompApellido),e_apellido);
        g_signal_connect(ingresar,"clicked",G_CALLBACK(ModificacionFactura),NULL);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);


        gtk_widget_set_halign(GTK_GRID(grid_cli),GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(GTK_GRID(grid_cli),20);
        gtk_notebook_append_page(notebook,grid_cli,gtk_label_new("MODIFICAR FACTURAS"));
        gtk_widget_show_all(grid_cli);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);

        nt[21] = false;
    }
}

void ModificarFactura (GtkButton *boton,gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    if (hayfactura){
        ModificarFactura2(notebook,fuente);
    }
    else
        MensajeError(boton,"INGRESE FACTURAS ANTES DE MODIFICARLAS");
}

void Facturas(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[7]){
        int param = 1;
        GtkWidget *grid_fac = gtk_grid_new();
        GtkWidget *texto = gtk_label_new("MENU FACTURAS");
        GtkWidget *agregar = gtk_button_new_with_label("AGREGAR FACTURAS");
        GtkWidget *eliminar = gtk_button_new_with_label("ELIMINAR FACTURAS");
        GtkWidget *modificar = gtk_button_new_with_label("MODIFICAR FACTURAS");
        GtkWidget *consultar = gtk_button_new_with_label("CONSULTAR FACTURAS");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(texto,fuente);

        gtk_grid_attach(GTK_GRID(grid_fac),texto,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_fac),agregar,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_fac),eliminar,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_fac),modificar,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_fac),consultar,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_fac),regreso,0,5,1,1);

        g_object_set_data(G_OBJECT(consultar),"param",GINT_TO_POINTER(param));
        g_signal_connect(agregar,"clicked",G_CALLBACK(AlmacenarFactura),NULL);
        g_signal_connect(modificar,"clicked",G_CALLBACK(ModificarFactura),notebook);
        g_signal_connect(eliminar,"clicked",G_CALLBACK(EliminarFactura),notebook);
        g_signal_connect(consultar,"clicked",G_CALLBACK(ConsultarFactura),NULL);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);


        gtk_widget_set_halign(GTK_GRID(grid_fac),GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(GTK_GRID(grid_fac),50);
        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_fac,gtk_label_new("FACTURAS"));
        gtk_widget_show_all(grid_fac);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[7] = false;
    }
}

void MenuFacturas(GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    printf ("ACCESO A MENU FACTURAS\n");

    Facturas(notebook,fuente);
}

// logica modulo 4 facturas

bool ExisteCliente(long int cedula){
    bool comp = true;

    if (*cont_c != 0){
        for (int i = 0; i < *cont_c;i++){
            if (cedula == vector_cli[i].cedula){
                comp = false;
                break;
            }
        }
    }
    return (comp);
}

void CedulaCliente(GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL){
        MensajeError(boton,"CEDULA INEXISTENTE");
        clientes = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayLetra(texto,longitud) == false){
            MensajeError(boton,"CEDULA INCORRECTA");
            clientes = false;
        }
        else{
            long int cedula;
            char *endptr;

            cedula = strtol(texto,&endptr,10);

            if (ExisteCliente(cedula) == false){
                MensajeError(boton,"CLIENTE YA REGISTRADO EN EL SISTEMA");
                clientes = false;
            }else{
                vector_cli[*cont_c].cedula = cedula;
            }

        }
    }
}

bool ComprobarEspacio (const char *nombre, int longitud){
    bool comp = true;
    for (int i = 0; i < longitud;i++){
        if (isspace(nombre[i])){
            comp = false;
            break;
        }
    }
    return comp;
}

void ComprobarApellido2(GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 70){
        MensajeError(boton,"APELLIDO INEXISTENTE");
        clientes = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayDigito(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false){
            MensajeError(boton,"EL APELLIDO ES INCORRECTO O CONTIENE ESPACIOS EN BLANCO");
            clientes = false;
        }
        else{
            strcpy(vector_cli[*cont_c].apellido,texto);
        }
    }
}

void ComprobarNombre2(GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    clientes = true;

    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 60){
        MensajeError(boton,"NOMBRE INEXISTENTE O INVALIDO");
        clientes = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayDigito(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false){
            MensajeError(boton,"EL NOMBRE ES INCORRECTO O CONTIENE ESPACIOS EN BLANCO");
            clientes = false;
        }
        else{
            strcpy(vector_cli[*cont_c].nombre,texto);
        }
    }
}

void ComprobarNumeral2(GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL){
        MensajeError(boton,"EL NUMERAL NO PUEDE SER NULO");
        clientes = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayLetra(texto,longitud) == false){
            MensajeError(boton,"EL NUMERAL NO PUEDE CONTENER ELEMENTOS DISTINTOS DE NUMEROS");
            clientes = false;
        }
        else{
            int num = atoi(texto);
            if (num < 412 || num > 426){
                MensajeError(boton,"EL NUMERAL NO PUEDE SER MENOR A 0412 O MAYOR A 0426");
                clientes = false;
            }
            else{
                vector_cli[*cont_c].numeral = num;
            }

        }

    }
}

void ComprobarTelefono2 (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL){
        MensajeError(boton,"EL NUMERO DE TELEFONO NO PUEDE SER NULO");
        clientes = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayLetra(texto,longitud) == false){
            MensajeError(boton,"EL NUMERO DE TELEFONO NO PUEDE CONTENER LETRAS");
            clientes = false;
        }
        else{
            long int tel;
            char *endptr;

            tel = strtol(texto,&endptr,10);

            if (tel < 1000000 || tel > 9999999){
                MensajeError(boton,"TELEFONO INCORRECTO");
                clientes = false;
            }
            else{
                vector_cli[*cont_c].telefono = tel;
            }

        }

    }
}

void ComprobarDireccion2 (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 100){
        MensajeError(boton,"DIRECCION INEXISTENTE O INVALIDA");
        clientes = false;
    }
    else{
        int longitud = strlen(texto);
        if (ComprobarEspacio(texto,longitud) == false)
            MensajeError(boton,"LA DIRECCION NO PUEDE CONTENER ESPACIOS EN BLANCO");
        else
            strcpy(vector_cli[*cont_c].direccion,texto);
    }
}

void RegistroCliente(GtkButton *boton, gpointer data){
    if (clientes == true){
        hayclientes = true;
        MensajeExito(boton,"CLIENTE REGISTRADO EXITOSAMENTE");
        vector_cli[*cont_c].codigo = *cont_c + 1;
        GuardarClientes("clientes.txt",vector_cli);
        (*cont_c)++;
        AlterarGlobal("cont_cli.txt",cont_c);
    }
}

void AgregarCliente2(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[11]){
        GtkWidget *grid_cli = gtk_grid_new();
        GtkWidget *mensaje = gtk_label_new("AGREGAR CLIENTES");
        GtkWidget *nombre = gtk_label_new("INGRESE EL NOMBRE DEL CLIENTE");
        GtkWidget *apellido = gtk_label_new ("INGRESE EL APELLIDO DEL CLIENTE");
        GtkWidget *cedula = gtk_label_new("INGRESE LA CEDULA DEL CLIENTE");
        GtkWidget *numeral = gtk_label_new("INGRESE EL NUMERAL TELEFONICO DEL CLIENTE EJEMPLO: 0424");
        GtkWidget *telefono = gtk_label_new("INGRESE EL NUMERO TELEFONICO DEL CLIENTE");
        GtkWidget *direccion = gtk_label_new("INGRESE LA DIRECCION DEL CLIENTE");
        GtkWidget *e_nombre = gtk_entry_new();
        GtkWidget *e_apellido = gtk_entry_new();
        GtkWidget *e_cedula = gtk_entry_new();
        GtkWidget *e_numeral = gtk_entry_new();
        GtkWidget *e_telefono = gtk_entry_new();
        GtkWidget *e_direccion = gtk_entry_new();
        GtkWidget *ok = gtk_button_new_with_label("CONFIRMAR");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(mensaje,fuente);


        gtk_grid_attach(GTK_GRID(grid_cli),mensaje,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),nombre,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),e_nombre,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),apellido,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),e_apellido,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),cedula,0,5,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),e_cedula,0,6,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),numeral,0,7,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),e_numeral,0,8,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),telefono,0,9,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),e_telefono,0,10,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),direccion,0,11,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),e_direccion,0,12,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),ok,0,13,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),regreso,0,14,1,1);



        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(ComprobarNombre2),e_nombre);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(ComprobarApellido2),e_apellido);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(CedulaCliente),e_cedula);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(ComprobarNumeral2),e_numeral);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(ComprobarTelefono2),e_telefono);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(ComprobarDireccion2),e_direccion);
        g_signal_connect(GTK_BUTTON(ok),"clicked",G_CALLBACK(RegistroCliente),NULL);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);

        gtk_widget_set_halign(GTK_GRID(grid_cli),GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(GTK_GRID(grid_cli),15);
        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_cli,gtk_label_new("AGREGAR CLIENTES"));
        gtk_widget_show_all(grid_cli);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[11] = false;
    }
}

void AgregarCliente(GtkButton* boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    printf ("ACCESO A AGREGAR CLIENTES\n");

    AgregarCliente2(notebook,fuente);
}

void ConsultarCliente2(GtkButton* boton, gpointer data){
    GtkWidget *dialog = gtk_dialog_new_with_buttons("CLIENTES REGISTRADOS",
                                                    GTK_WINDOW(gtk_widget_get_toplevel(ventana)),
                                                    GTK_DIALOG_MODAL,
                                                    "Cerrar",
                                                    GTK_RESPONSE_CLOSE,
                                                    NULL);
    GtkWidget *scroll = gtk_scrolled_window_new(NULL,NULL);
    gtk_widget_set_size_request(scroll,900,500);

    GtkWidget *texto = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(texto), FALSE);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(texto), FALSE);

    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(texto));

    PangoFontDescription *fuentes = pango_font_description_from_string("Comic Sans Ms 12");
    gtk_widget_override_font(texto, fuentes);
    pango_font_description_free(fuentes);


    for (int i = 0; i < *cont_c; i++) {
        char elemento [500];
        snprintf(elemento, sizeof(elemento), "Codigo %d Nombre %s Apellido %s Cedula %ld Direccion %s Numero Telefonico 0%d-%ld Ventas %d\n",
                 vector_cli[i].codigo,vector_cli[i].nombre,vector_cli[i].apellido,vector_cli[i].cedula,vector_cli[i].direccion,
                 vector_cli[i].numeral,vector_cli[i].telefono,vector_cli[i].ventas);
        gtk_text_buffer_insert_at_cursor(buffer, elemento, -1);
    }

    gtk_container_add(GTK_CONTAINER(scroll), texto);
    GtkWidget *productos = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_container_add(GTK_CONTAINER(productos), scroll);

    gtk_widget_show_all(dialog);

    gtk_dialog_run(GTK_DIALOG(dialog));

    gtk_widget_destroy(dialog);


}


void ConsultarCliente(GtkButton* boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    if (hayclientes == false)
        MensajeError(notebook,"DEBE HABER CLIENTES ANTES DE PODER CONSULTARLOS");
    else{
        printf ("ACCESO A CONSULTAR CLIENTES\n");
        ConsultarCliente2(notebook,fuente);
    }
}

void BorrarCliente(int codigo){
    if (codigo == *cont_c){
        (*cont_c)--;
    }
    else{
        for (int i = codigo;i < *cont_c - 1;i++){
            vector_cli[i].codigo = vector_cli[i+1].codigo-1;
            strcpy(vector_cli[i].nombre,vector_cli[i+1].nombre);
            strcpy(vector_cli[i].apellido,vector_cli[i+1].apellido);
            vector_cli[i].cedula = vector_cli[i+1].cedula;
            vector_cli[i].numeral = vector_cli[i+1].numeral;
            vector_cli[i].telefono = vector_cli[i+1].telefono;
            strcpy(vector_cli[i].direccion,vector_cli[i+1].direccion);
        }
        (*cont_c)--;
        ActualizarClientes ("clientes.txt",vector_cli);
    }

}

void ComprobarCodigo (GtkWidget *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    if (*cont_c == 0)
        hayclientes = false;

    if (strlen(texto) == 0 || texto == NULL)
        MensajeError(boton,"EL CODIGO DEL CLIENTE A ELIMINAR NO PUEDE SER NULO");
    else{
        if (!hayclientes)
            MensajeError(boton,"USTED HA BORRADO TODOS LOS CLIENTES REGISTRADOS, INGRESE NUEVAMENTE");
        else{
            int longitud = strlen(texto);
            if (HayLetra(texto,longitud) == false)
                MensajeError(boton,"EL CODIGO NO PUEDE CONTENER CARACTERES");
            else{
                int codigo = atoi(texto);
                if (codigo > *cont_c || codigo == 0)
                    MensajeError(boton,"EL CODIGO NO EXISTE");
                else{
                    BorrarCliente(codigo-1);
                    AlterarGlobal("cont_cli.txt",cont_c);
                    MensajeExito(boton,"CLIENTE ELIMINADO EXITOSAMENTE");
                }
            }
        }
    }
}

void EliminarCliente2(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[12]){
        GtkWidget *grid_cli = gtk_grid_new();
        GtkWidget *titulo = gtk_label_new("ELIMINAR CLIENTES");
        GtkWidget *codigo = gtk_label_new("INGRESE EL CODIGO DEL PRODUCTO QUE DESEA ELIMINAR");
        GtkWidget *entry = gtk_entry_new();
        GtkWidget *confirmar = gtk_button_new_with_label("CONFIRMAR");
        GtkWidget *consultar = gtk_button_new_with_label("CONSULTAR CLIENTES REGISTRADOS");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(titulo,fuente);
        pango_font_description_set_size(fuente, EstablecerFuente(2) * PANGO_SCALE);
        gtk_widget_modify_font(codigo,fuente);

        gtk_grid_attach(GTK_GRID(grid_cli),titulo,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),codigo,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),entry,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),confirmar,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),consultar,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),regreso,0,5,1,1);

        g_signal_connect(GTK_BUTTON(confirmar),"clicked",G_CALLBACK(ComprobarCodigo),entry);
        g_signal_connect(GTK_BUTTON(consultar),"clicked",G_CALLBACK(ConsultarCliente2),notebook);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);


        gtk_widget_set_halign(GTK_GRID(grid_cli),GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(GTK_GRID(grid_cli),50);

        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_cli,gtk_label_new("ELIMINAR CLIENTES"));
        gtk_widget_show_all(grid_cli);

        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[12] = false;
    }
}

void EliminarCliente(GtkButton* boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    if (hayclientes == false)
        MensajeError(notebook,"DEBE HABER CLIENTES ANTES DE PODER ELIMINARLOS");
    else{
        printf ("ACCESO A ELIMINAR CLIENTES\n");
        EliminarCliente2(notebook,fuente);
    }
}

bool ModificarCedula(long int codigo){
    for (int i = 0; i < *cont_c;i++){
        if (codigo == vector_cli[i].cedula)
            return  true;

    }
    return false;
}

void Cedula(GtkButton* boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    modificacion = true;
    if (strlen(texto) == 0 || texto == NULL){
        MensajeError(boton,"LA CEDULA DEL CLIENTE A MODIFICAR NO PUEDE SER NULA");
        modificacion = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayLetra(texto,longitud) == false){
             MensajeError(boton,"LA CEDULA NO PUEDE CONTENER CARACTERES");
            modificacion = false;
        }
        else{
            char *endptr;
            long int codigo = strtol(texto,&endptr,10);
            if (ModificarCedula(codigo) == false){
                MensajeError(boton,"LA CEDULA DEL CLIENTE NO EXISTE");
                modificacion = false;
            }
            else
                cedula_cli = codigo;
        }

    }
}

void ModificarDireccion (GtkButton* boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL){
        MensajeError(boton,"LA NUEVA DIRECCION NO PUEDE SER NULA");
        modificacion = false;
    }
    else{
        int longitud = strlen(texto);
        if (ComprobarEspacio(texto,longitud) == false)
            MensajeError(boton,"LA NUEVA DIRECCION NO PUEDE CONTENER ESPACIOS");
        else
            strcpy(temp_direccion,texto);
    }
}

void ModificarNumeral (GtkButton* boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL){
        MensajeError(boton,"EL NUMERAL NO PUEDE SER NULO");
        modificacion = false;
    }
    else{
        esnumero = ComprobarDigito(texto,1);
        if (esnumero == false){
            MensajeError(boton,"EL NUMERAL NO PUEDE CONTENER ESPACIOS EN BLANCO O LETRAS");
            modificacion = false;
        }
        else{
            int aux = atoi(texto);
            if (aux < 412 || aux > 426){
                MensajeError(boton,"EL NUMERAL DEBE ESTAR EN EL RANGO 0412 - 0426");
                modificacion = false;
            }
            else
                temp_cant = aux;
        }

    }
}


void ModificarTelefono (GtkButton* boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (strlen(texto) == 0 || texto == NULL){
        MensajeError(boton,"LA NUEVA DIRECCION NO PUEDE SER NULA");
        modificacion = false;
    }
    else{
        esnumero = ComprobarDigito(texto,1);
        if (esnumero == false){
            MensajeError(boton,"EL TELEFONO A MODIFICAR NO PUEDE CONTENER LETRAS O ESPACIOS EN BLANCO");
            modificacion = false;
        }
        else{
            char *endptr;
            long int tel = strtol(texto,&endptr,10);
            if (tel < 1000000 || tel > 9999999){
                MensajeError(boton,"TELEFONO INCORRECTO");
                modificacion = false;
            }
            temp_tel = tel;
        }
    }
}

void ModificacionCliente (GtkWidget *boton, gpointer data){
    if (modificacion){
        int pos;

        for (int i = 0; i < *cont_c;i++){
            if (cedula_cli == vector_cli[i].cedula){
                pos = vector_cli[i].codigo - 1;
                break;
            }
        }
        strcpy(vector_cli[pos].direccion,temp_direccion);
        vector_cli[pos].numeral = temp_cant;
        vector_cli[pos].telefono = temp_tel;
        ActualizarClientes("clientes.txt",vector_cli);
        MensajeExito(boton,"MODIFICACION REALIZADA EXITOSAMENTE");
    }
}

void ModificarCliente2(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[13]){
        GtkWidget *grid_cli = gtk_grid_new();
        GtkWidget *titulo = gtk_label_new("MODIFICAR CLIENTES");
        GtkWidget *cedula = gtk_label_new("CEDULA DEL CLIENTE A MODIFICAR");
        GtkWidget *numeral = gtk_label_new("INGRESE EL NUMERAL A MODIFICAR");
        GtkWidget *telefono = gtk_label_new("INGRESE EL TELEFONO A MODIFICAR");
        GtkWidget *direccion = gtk_label_new("INGRESE LA DIRECCION A MODIFICAR");
        GtkWidget *e_cedula = gtk_entry_new();
        GtkWidget *e_numeral = gtk_entry_new();
        GtkWidget *e_telefono = gtk_entry_new();
        GtkWidget *e_direccion = gtk_entry_new();
        GtkWidget *ingresar = gtk_button_new_with_label("CONFIRMAR");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(titulo,fuente);
        pango_font_description_set_size(fuente, EstablecerFuente(3) * PANGO_SCALE);
        gtk_widget_modify_font(cedula,fuente);
        gtk_widget_modify_font(numeral,fuente);
        gtk_widget_modify_font(telefono,fuente);
        gtk_widget_modify_font(direccion,fuente);

        gtk_grid_attach(GTK_GRID(grid_cli),titulo,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),cedula,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),e_cedula,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),numeral,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),e_numeral,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),telefono,0,5,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),e_telefono,0,6,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),direccion,0,7,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),e_direccion,0,8,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),ingresar,0,9,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),regreso,0,10,1,1);

        g_signal_connect(GTK_BUTTON(ingresar),"clicked",G_CALLBACK(Cedula),e_cedula);
        g_signal_connect(GTK_BUTTON(ingresar),"clicked",G_CALLBACK(ModificarDireccion),e_direccion);
        g_signal_connect(GTK_BUTTON(ingresar),"clicked",G_CALLBACK(ModificarNumeral),e_numeral);
        g_signal_connect(GTK_BUTTON(ingresar),"clicked",G_CALLBACK(ModificarTelefono),e_telefono);
        g_signal_connect(GTK_BUTTON(ingresar),"clicked",G_CALLBACK(ModificacionCliente),NULL);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);


        gtk_widget_set_halign(GTK_GRID(grid_cli),GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(GTK_GRID(grid_cli),20);
        gtk_notebook_append_page(notebook,grid_cli,gtk_label_new("MODIFICAR CLIENTES"));
        gtk_widget_show_all(grid_cli);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[13] = false;
    }

}

void ModificarCliente(GtkButton* boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");

    if (hayclientes == false)
        MensajeError(notebook,"DEBE HABER CLIENTES ANTES DE PODER MODIFICARLOS");
    else{
        printf ("ACCESO A MODIFICAR CLIENTES\n");
        ModificarCliente2(notebook,fuente);
    }
}

void Clientes(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[8]){
        GtkWidget *grid_cli = gtk_grid_new();
        GtkWidget *texto = gtk_label_new("MENU CLIENTES");
        GtkWidget *agregar = gtk_button_new_with_label("AGREGAR CLIENTES");
        GtkWidget *eliminar = gtk_button_new_with_label("ELIMINAR CLIENTES");
        GtkWidget *modificar = gtk_button_new_with_label("MODIFICAR CLIENTES");
        GtkWidget *consultar = gtk_button_new_with_label("CONSULTAR CLIENTES");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(texto,fuente);

        gtk_grid_attach(GTK_GRID(grid_cli),texto,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),agregar,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),eliminar,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),modificar,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),consultar,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_cli),regreso,0,5,1,1);


        gtk_widget_set_halign(GTK_GRID(grid_cli),GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(GTK_GRID(grid_cli),50);

        g_signal_connect(GTK_BUTTON(agregar),"clicked",G_CALLBACK(AgregarCliente),notebook);
        g_signal_connect(GTK_BUTTON(consultar),"clicked",G_CALLBACK(ConsultarCliente),notebook);
        g_signal_connect(GTK_BUTTON(eliminar),"clicked",G_CALLBACK(EliminarCliente),notebook);
        g_signal_connect(GTK_BUTTON(modificar),"clicked",G_CALLBACK(ModificarCliente),notebook);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);


        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_cli,gtk_label_new("CLIENTES"));
        gtk_widget_show_all(grid_cli);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[8] = false;
    }
}

void MenuClientes(GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    printf ("ACCESO A MENU CLIENTES\n");

    Clientes(notebook,fuente);
}

// logica modulo 5 clientes

void NombreCajero (GtkWidget *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    caja = true;
    if (texto == NULL || strlen(texto) == 0 || strlen(texto) > 50){
        MensajeError(boton,"NOMBRE INCORRECTO");
        caja = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayDigito(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false){
            MensajeError(boton,"EL NOMBRE NO PUEDE CONTENER NUMEROS O ESPACIOS EN BLANCO");
            caja = false;
        }
        else
            strcpy(temp_nombre,texto);

    }

}

void ApellidoCajero (GtkWidget *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (texto == NULL || strlen(texto) == 0 || strlen(texto) > 60){
        MensajeError(boton,"APELLIDO INCORRECTO");
        caja = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayDigito(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false){
            MensajeError(boton,"EL APELLIDO NO PUEDE CONTENER NUMEROS O ESPACIOS EN BLANCO");
            caja = false;
        }
        else
            strcpy(temp_direccion,texto);

    }

}


void GuardarCaja (const char *nombre,CA vector []){
    FILE *almacenar = fopen(nombre, "a");

	if (almacenar == NULL) {
        printf("No se pudo abrir el archivo para guardar los datos de las cajas.\n");
        gtk_main_quit();
    }
    else{
        fprintf(almacenar,"Caja %d Cajero %s %s Encargado %s %s\n",vector[*cajas].numero_c,
                vector[*cajas].nombre,vector[*cajas].apellido,vector[*cajas].n_encargado,
                vector[*cajas].a_encargado);
    }
    fclose(almacenar);
}

void RegistroCajero (GtkWidget *boton, gpointer data){
    if (caja){
        if (*cajas == CAJAS)
            MensajeError(boton,"YA NO SE PUEDEN REGISTRAR MAS CAJAS");
        else{
            haycaja = true;
            char nombre [50];
            char apellido [60];
            int num = *cajas + 1;

            vector_caja[*cajas].numero_c = num;
            strcpy(vector_caja[*cajas].nombre,temp_nombre);
            strcpy(vector_caja[*cajas].apellido,temp_direccion);

            switch (num){
                case 1:
                    strcpy(nombre,"Josue");
                    strcpy(apellido,"Medina");
                break;

                case 2:
                    strcpy(nombre,"Edel");
                    strcpy(apellido,"Jimenez");
                break;

                case 3:
                    strcpy(nombre,"Axel");
                    strcpy(apellido,"Estrada");
                break;

                case 4:
                    strcpy(nombre,"Luis");
                    strcpy(apellido,"Leon");
                break;

                case 5:
                    strcpy(nombre,"Santiago");
                    strcpy(apellido,"Bolivar");
                break;
            }
            strcpy(vector_caja[*cajas].n_encargado,nombre);
            strcpy(vector_caja[*cajas].a_encargado,apellido);
            GuardarCaja("cajas.txt",vector_caja);

            (*cajas)++;
            AlterarGlobal("cont_caja.txt",cajas);
            MensajeExito(boton,"CAJA REGISTRADA EXITOSAMENTE");
        }
    }
}

void RegistroCaja2(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[16]){
        GtkWidget *grid_caja = gtk_grid_new();
        GtkWidget *titulo = gtk_label_new("REGISTRO DE CAJAS");
        GtkWidget *nombre_c = gtk_label_new("INGRESE EL NOMBRE DEL CAJERO");
        GtkWidget *apellido_c = gtk_label_new("INGRESE EL APELLIDO DEL CAJERO");
        GtkWidget *textbox = gtk_entry_new();
        GtkWidget *textbox2 = gtk_entry_new();
        GtkWidget *confirmar = gtk_button_new_with_label("CONFIRMAR");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(titulo,fuente);
        pango_font_description_set_size(fuente, EstablecerFuente(2) * PANGO_SCALE);
        gtk_widget_modify_font(nombre_c,fuente);
        gtk_widget_modify_font(apellido_c,fuente);

        gtk_grid_attach(GTK_GRID(grid_caja),titulo,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_caja),nombre_c,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_caja),textbox,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_caja),apellido_c,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_caja),textbox2,0,5,1,1);
        gtk_grid_attach(GTK_GRID(grid_caja),confirmar,0,6,1,1);
        gtk_grid_attach(GTK_GRID(grid_caja),regreso,0,7,1,1);

        gtk_widget_set_halign(grid_caja,GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(grid_caja,40);

        g_signal_connect(confirmar,"clicked",G_CALLBACK(NombreCajero),textbox);
        g_signal_connect(confirmar,"clicked",G_CALLBACK(ApellidoCajero),textbox2);
        g_signal_connect(confirmar,"clicked",G_CALLBACK(RegistroCajero),NULL);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);



        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_caja,gtk_label_new("REGISTRO DE CAJA"));
        gtk_widget_show_all(grid_caja);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);

        nt[16] = false;
    }
}

void RegistroCaja(GtkButton* boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");

    if (*cajas == CAJAS)
        MensajeError(boton,"YA SE HAN REGISTRADO LOS DATOS DE TODAS LAS CAJAS EXISTENETES");
    else
        RegistroCaja2(notebook,fuente);
}

void ActualizarCaja(const char *nombre,CA vec[]){
    FILE* sobrescribir = fopen (nombre,"w");

    if (sobrescribir == NULL){
        printf ("ERROR FATAL AL SOBRESCRIBIR LOS DATOS DEL FICHERO\n");
        gtk_main_quit();
    }
    else{
        for (int i = 0; i < *cajas;i++){
            fprintf(sobrescribir,"Caja %d Cajero %s %s Encargado %s %s\n",
                    vec[i].numero_c,vec[i].nombre,vec[i].apellido,vec[i].n_encargado,
                    vec[i].a_encargado);
        }
    }

    fclose(sobrescribir);


}

void EliminarCajita (int caja){
    if (caja == *cajas)
        (*cajas)--;
    else{
        caja--;
        for (int i = caja; i < *cajas - 1;i++){
            vector_caja[i].numero_c = vector_caja[i+1].numero_c - 1;
            strcpy(vector_caja[i].nombre,vector_caja[i+1].nombre);
            strcpy(vector_caja[i].apellido,vector_caja[i+1].apellido);
        }
        (*cajas)--;
    }
}

void Caja (GtkButton* boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    if (*cajas == 0){
        MensajeError(boton,"USTED HA ELIMINADO TODAS LAS CAJAS, INGRESE NUEVAMENTE LOS DATOS");
        haycaja = false;
    }
    else{
        if (texto == NULL || strlen(texto) >= 2)
            MensajeError(boton,"CAJA INCORRECTA");
        else{
            int longitud = strlen(texto);
            if(HayLetra(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false)
                MensajeError(boton,"LA CAJA NO PUEDE CONTENER LETRAS O ESPACIOS EN BLANCO");
            else{
                int caja = atoi(texto);
                if (caja < 1 || caja > *cajas)
                    MensajeError(boton,"LA CAJA NO EXISTE");
                else{
                    EliminarCajita(caja);
                    AlterarGlobal("cont_caja.txt",cajas);
                    ActualizarCaja("cajas.txt",vector_caja);
                    MensajeExito(boton,"CAJA ELIMINADA SATISFACTORIAMENTE");
                }
            }
        }
    }
}

void EliminarCaja2(GtkNotebook *notebook, PangoFontDescription*fuente){
    if (nt[17]){
        GtkWidget *grid_caja = gtk_grid_new();
        GtkWidget *titulo = gtk_label_new("ELIMINAR PRODUCTOS");
        GtkWidget *caja = gtk_label_new("INGRESE LA CAJA QUE DESEA ELMINAR");
        GtkWidget *entry = gtk_entry_new();
        GtkWidget *boton = gtk_button_new_with_label("CONFIRMAR");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        gtk_grid_attach(grid_caja,titulo,0,0,1,1);
        gtk_grid_attach(grid_caja,caja,0,1,1,1);
        gtk_grid_attach(grid_caja,entry,0,2,1,1);
        gtk_grid_attach(grid_caja,boton,0,3,1,1);
        gtk_grid_attach(grid_caja,regreso,0,4,1,1);

        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(titulo,fuente);
        pango_font_description_set_size(fuente, EstablecerFuente(2) * PANGO_SCALE);
        gtk_widget_modify_font(caja,fuente);
        gtk_widget_set_halign(grid_caja,GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(grid_caja,20);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);


        g_signal_connect(boton,"clicked",G_CALLBACK(Caja),entry);
        gtk_notebook_append_page(notebook,grid_caja,gtk_label_new("ELIMINAR CAJA"));
        gtk_widget_show_all(grid_caja);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[17] = false;
    }

}

void EliminarCaja (GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");

    if (!haycaja)
        MensajeError(boton,"NO HAY DATOS EN LAS CAJAS, POR FAVOR INGRESELOS");
    else
        EliminarCaja2(notebook,fuente);

}

void ConsultarCaja (GtkButton *boton){
    if (!haycaja)
        MensajeError(boton,"DEBE CARGAR LAS CAJAS ANTES DE PODER CONSULTARLAS");
    else{
        GtkWidget *dialog = gtk_dialog_new_with_buttons("CAJAS REGISTRADAS",
                                                        GTK_WINDOW(gtk_widget_get_toplevel(ventana)),
                                                        GTK_DIALOG_MODAL,
                                                        "Cerrar",
                                                        GTK_RESPONSE_CLOSE,
                                                        NULL);

        GtkWidget *scroll = gtk_scrolled_window_new(NULL,NULL);
        gtk_widget_set_size_request(scroll,500,500);

        GtkWidget *texto = gtk_text_view_new();
        gtk_text_view_set_editable(GTK_TEXT_VIEW(texto), FALSE);
        gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(texto), FALSE);

        GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(texto));

        PangoFontDescription *fuentes = pango_font_description_from_string("Comic Sans Ms 12");
        gtk_widget_override_font(texto, fuentes);
        pango_font_description_free(fuentes);


        for (int i = 0; i < *cajas; i++) {
            char elemento [500];
            snprintf(elemento, sizeof(elemento), "Caja %d Cajero %s %s Encargado %s %s\n",vector_caja[i].numero_c,
                     vector_caja[i].nombre,vector_caja[i].apellido,vector_caja[i].n_encargado,vector_caja[i].a_encargado);
            gtk_text_buffer_insert_at_cursor(buffer, elemento, -1);
        }

        gtk_container_add(GTK_CONTAINER(scroll), texto);
        GtkWidget *productos = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
        gtk_container_add(GTK_CONTAINER(productos), scroll);

        gtk_widget_show_all(dialog);

        gtk_dialog_run(GTK_DIALOG(dialog));

        gtk_widget_destroy(dialog);
    }
}

void NumCaja (GtkButton *boton, gpointer data){
    modificacion = true;
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));

    if (texto == NULL || strlen(texto) > 2){
        MensajeError(boton,"CODIGO INCORRECTO");
        modificacion = false;
    }
    else{
        int longitud = strlen(texto);
        if (HayLetra(texto,longitud) == false || ComprobarEspacio(texto,longitud) == false){
            MensajeError(boton,"EL NUMERO DE CAJA NO PUEDE CONTENER LETRAS O ESPACIOS EN BLANCO");
            modificacion = false;
        }
        else{
            int num = atoi(texto);
            if (num < 1 || num > *cajas){
                MensajeError(boton,"EL NUMERO DE LA CAJA ES INEXISTENTE");
                modificacion = false;
            }
            else
                codigo_mod = num;
        }

    }
}

void NombreCajero2 (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 50){
        MensajeError(boton,"NOMBRE INCORRECTO O NULO");
        modificacion = false;
    }
    else{
        int longitud = strlen(texto);
        if (ComprobarEspacio(texto,longitud) == false || HayDigito(texto,longitud) == false){
            MensajeError(boton,"EL NOMBRE NO PUEDE CONTENER ESPACIOS EN BLANCO O DIGITOS");
            modificacion = false;
        }
        else
            strcpy(temp_nombre,texto);
    }
}

void ApellidoCajero2 (GtkButton *boton, gpointer data){
    const char *texto = gtk_entry_get_text(GTK_ENTRY((GtkWidget *)data));
    if (strlen(texto) == 0 || texto == NULL || strlen(texto) > 60){
        MensajeError(boton,"APELLIDO INCORRECTO O NULO");
        modificacion = false;
    }
    else{
        int longitud = strlen(texto);
        if (ComprobarEspacio(texto,longitud) == false || HayDigito(texto,longitud) == false){
            MensajeError(boton,"EL APELLIDO NO PUEDE CONTENER ESPACIOS EN BLANCO O DIGITOS");
            modificacion = false;
        }
        else
            strcpy(temp_direccion,texto);
    }
}



void ModificacionCaja (GtkButton *boton, gpointer data){
    if (modificacion){
        int pos = codigo_mod - 1;

        strcpy(vector_caja[pos].nombre,temp_nombre);
        strcpy(vector_caja[pos].apellido,temp_direccion);
        ActualizarCaja("cajas.txt",vector_caja);
        MensajeExito(boton,"MODIFICACION EXITOSA");

    }
}

void ModificarCaja2(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[18]){
        GtkWidget *grid = gtk_grid_new();
        GtkWidget *titulo = gtk_label_new("MODIFICAR CAJAS");
        GtkWidget *codigo = gtk_label_new("INGRESE LA CAJA A MODIFICAR");
        GtkWidget *nombre = gtk_label_new("INGRESE EL NOMBRE A MODIFICAR");
        GtkWidget *apellido = gtk_label_new("INGRESE EL APELLIDO A MODIFICAR");
        GtkWidget *entry = gtk_entry_new();
        GtkWidget *entry2 = gtk_entry_new();
        GtkWidget *entry3 = gtk_entry_new();
        GtkWidget *boton = gtk_button_new_with_label("CONFIRMAR");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        gtk_grid_attach(grid,titulo,0,0,1,1);
        gtk_grid_attach(grid,codigo,0,1,1,1);
        gtk_grid_attach(grid,entry,0,2,1,1);
        gtk_grid_attach(grid,nombre,0,3,1,1);
        gtk_grid_attach(grid,entry2,0,4,1,1);
        gtk_grid_attach(grid,apellido,0,5,1,1);
        gtk_grid_attach(grid,entry3,0,6,1,1);
        gtk_grid_attach(grid,boton,0,7,1,1);
        gtk_grid_attach(grid,regreso,0,8,1,1);
        g_signal_connect(boton,"clicked",G_CALLBACK(NumCaja),entry);
        g_signal_connect(boton,"clicked",G_CALLBACK(NombreCajero2),entry2);
        g_signal_connect(boton,"clicked",G_CALLBACK(ApellidoCajero2),entry3);
        g_signal_connect(boton,"clicked",G_CALLBACK(ModificacionCaja),NULL);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);


        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(titulo,fuente);
        pango_font_description_set_size(fuente, EstablecerFuente(2) * PANGO_SCALE);
        gtk_widget_modify_font(codigo,fuente);
        gtk_widget_modify_font(nombre,fuente);
        gtk_widget_modify_font(apellido,fuente);

        gtk_widget_set_halign(grid,GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(grid,20);


        gtk_notebook_append_page(notebook,grid,gtk_label_new("MODIFICAR CAJA"));
        gtk_widget_show_all(grid);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[18] = false;
    }
}

void ModificarCaja (GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");

    if (!haycaja)
        MensajeError(boton,"NO HAY DATOS EN LAS CAJAS, POR FAVOR INGRESELOS");
    else
        ModificarCaja2(notebook,fuente);
}

void Acum(int num_caja){
    float total [4];
    for (int i = 0; i < 4;i++){
        total[i] = 0;
    }
    int comp = 0;
    for (int i = 0; i < *cont_f;i++){
        if (vector_fac[i].caja == num_caja){
            comp = 1;
            int cant = vector_fac[i].cantidad;
            for (int j = 0; j < cant;j++){
                total[0] += vector_fac[i].contenido[j].bolivares;
                total[1] += vector_fac[i].contenido[j].dolares;
                total[2] += vector_fac[i].contenido[j].euros;
                total[3] += vector_fac[i].contenido[j].pesos;
            }
        }
    }

    if (comp == 1)
        GenerarTotalidad(total);
}

void TotalidadCaja(GtkButton *boton, gpointer data){
    if (!hayfactura)
        MensajeError(boton,"NO SE PUEDE ACCEDER A LA TOTALIDAD DE CAJAS SI NO HAY FACTURAS REGISTRADAS");
    else{
            GtkWidget *dialog = gtk_dialog_new_with_buttons("Seleccionar Caja",
                                                   GTK_WINDOW(ventana),
                                                   GTK_DIALOG_MODAL,
                                                   "Aceptar",
                                                   GTK_RESPONSE_ACCEPT,
                                                   "Cancelar",
                                                   GTK_RESPONSE_CANCEL,
                                                   NULL);
        GtkWidget *combo = gtk_combo_box_text_new();
        for (int i = 0; i < *cajas; i++) {
            char caja[10];
            snprintf(caja, sizeof(caja), "%d", vector_caja[i].numero_c);

            gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), caja);
        }

        gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);

        GtkWidget *contenido = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
        gtk_box_pack_start(GTK_BOX(contenido), combo, true,true, 0);

        gtk_widget_show_all(dialog);
        gint respuesta = gtk_dialog_run(GTK_DIALOG(dialog));

        if (respuesta == GTK_RESPONSE_ACCEPT) {
            int num_caja = gtk_combo_box_get_active(GTK_COMBO_BOX(combo));
            if (num_caja >= 0 && num_caja < *cajas) {
                int num = vector_caja[num_caja].numero_c;
                Acum(num);
            }
        }
        gtk_widget_destroy(dialog);
    }

}

void Cajas(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[23]){
        GtkWidget *grid_caja = gtk_grid_new();
        GtkWidget *texto = gtk_label_new("MENU CAJAS");
        GtkWidget *agregar = gtk_button_new_with_label("AGREGAR CAJAS");
        GtkWidget *eliminar = gtk_button_new_with_label("ELIMINAR CAJAS");
        GtkWidget *modificar = gtk_button_new_with_label("MODIFICAR CAJAS");
        GtkWidget *consultar = gtk_button_new_with_label("CONSULTAR CAJAS");
        GtkWidget *totalidad = gtk_button_new_with_label("FACTURACION");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(texto,fuente);

        gtk_grid_attach(GTK_GRID(grid_caja),texto,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_caja),agregar,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_caja),eliminar,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_caja),modificar,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_caja),consultar,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_caja),totalidad,0,5,1,1);
        gtk_grid_attach(GTK_GRID(grid_caja),regreso,0,6,1,1);

        g_signal_connect(GTK_BUTTON(agregar),"clicked",G_CALLBACK(RegistroCaja),notebook);
        g_signal_connect(GTK_BUTTON(modificar),"clicked",G_CALLBACK(ModificarCaja),notebook);
        g_signal_connect(GTK_BUTTON(consultar),"clicked",G_CALLBACK(ConsultarCaja),NULL);
        g_signal_connect(GTK_BUTTON(eliminar),"clicked",G_CALLBACK(EliminarCaja),notebook);
        g_signal_connect(GTK_BUTTON(totalidad),"clicked",G_CALLBACK(TotalidadCaja),notebook);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);


        gtk_widget_set_halign(GTK_GRID(grid_caja),GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(GTK_GRID(grid_caja),50);

        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_caja,gtk_label_new("CAJAS"));
        gtk_widget_show_all(grid_caja);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[23] =false;
    }
}

void MenuCajas(GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    printf ("ACCESO A MENU CAJAS\n");

    Cajas(notebook,fuente);
}

// logica modulo 6 cajas

void CopiarVector (PROD vector1[], PROD vector2 [], int dim){
    for (int i = 0; i < dim;i++){
        vector1[i] = vector2[i];
    }
}

void Intercambio (PROD vector [], int i, int j){
    PROD aux = vector[i];
    vector[i] = vector[j];
    vector[j] = aux;
}

void QuickSort(PROD vector [], int inicio, int fin){
    int izq,der,pivote;

	izq = inicio;
	der = fin;

	pivote = vector[(izq+der)/2].compras;

	do{
		while (vector[izq].compras < pivote && izq < fin){
			izq++;
		}


		while (vector[der].compras > pivote && der > inicio){
			der--;
		}

		if (izq <= der){
            Intercambio (vector,izq,der);
			izq++;
			der--;
		}
	}while (izq <= der);

	if (inicio <= der){
		QuickSort (vector,inicio, der);
	}

	if (fin > izq){
		QuickSort (vector,izq, fin);
	}
}

void MasVendido (GtkButton *boton){
    if (hayventa && hayproductos){
        CopiarVector(vector_aux,vector_prod,*cont);
        QuickSort(vector_aux,0,*cont - 1);

        GtkWidget *dialog = gtk_dialog_new_with_buttons("PRODUCTO MAS VENDIDO",
                                                        GTK_WINDOW(gtk_widget_get_toplevel(ventana)),
                                                        GTK_DIALOG_MODAL,
                                                        "Cerrar",
                                                        GTK_RESPONSE_CLOSE,
                                                        NULL);
        GtkWidget *scroll = gtk_scrolled_window_new(NULL,NULL);
        gtk_widget_set_size_request(scroll,800,500);

        GtkWidget *texto = gtk_text_view_new();
        gtk_text_view_set_editable(GTK_TEXT_VIEW(texto), FALSE);
        gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(texto), FALSE);

        GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(texto));

        PangoFontDescription *fuentes = pango_font_description_from_string("Comic Sans Ms 12");
        gtk_widget_override_font(texto, fuentes);
        pango_font_description_free(fuentes);

        char elemento [500];
        snprintf(elemento, sizeof(elemento), "Codigo %d Nombre %s Cantidad %d Precio %.2f Dolares: %.2f Euro: %.2f Peso %.2f Compras %d\n",
                 vector_aux[*cont - 1].codigo,vector_aux[*cont - 1].descripcion,vector_aux[*cont - 1].cantidad,
                 vector_aux[*cont - 1].precio,vector_aux[*cont - 1].dolar,vector_aux[*cont - 1].euro,
                 vector_aux[*cont - 1].peso, vector_aux[*cont - 1].compras);

        gtk_text_buffer_insert_at_cursor(buffer, elemento, -1);

        gtk_container_add(GTK_CONTAINER(scroll), texto);
        GtkWidget *productos = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
        gtk_container_add(GTK_CONTAINER(productos), scroll);

        gtk_widget_show_all(dialog);

        gtk_dialog_run(GTK_DIALOG(dialog));

        gtk_widget_destroy(dialog);

    }
    else
        MensajeError(boton,"DEBE REGISTRAR VENTAS O PRODUCTOS PARA VISUALIZAR ESTE REPORTE");
}


void ClientesConVentas (GtkButton *boton){
    if (hayclientes && hayventa){
        GtkWidget *dialog = gtk_dialog_new_with_buttons("CLIENTES CON COMPRAS",
                                                        GTK_WINDOW(gtk_widget_get_toplevel(ventana)),
                                                        GTK_DIALOG_MODAL,
                                                        "Cerrar",
                                                        GTK_RESPONSE_CLOSE,
                                                        NULL);
        GtkWidget *scroll = gtk_scrolled_window_new(NULL,NULL);
        gtk_widget_set_size_request(scroll,1100,500);

        GtkWidget *texto = gtk_text_view_new();
        gtk_text_view_set_editable(GTK_TEXT_VIEW(texto), FALSE);
        gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(texto), FALSE);

        GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(texto));

        PangoFontDescription *fuentes = pango_font_description_from_string("Comic Sans Ms 12");
        gtk_widget_override_font(texto, fuentes);
        pango_font_description_free(fuentes);


        for (int i = 0; i < *cont_c; i++) {
            char elemento [500];
            if (vector_cli[i].ventas != 0){
                snprintf(elemento, sizeof(elemento), "Codigo %d Nombre %s Apellido %s Cedula %ld Direccion %s Numero Telefonico 0%d-%ld Compras %d\n",
                         vector_cli[i].codigo,vector_cli[i].nombre,vector_cli[i].apellido,
                         vector_cli[i].cedula,vector_cli[i].direccion,vector_cli[i].numeral,vector_cli[i].telefono,
                         vector_cli[i].ventas);
                gtk_text_buffer_insert_at_cursor(buffer, elemento, -1);
            }
        }

        gtk_container_add(GTK_CONTAINER(scroll), texto);
        GtkWidget *productos = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
        gtk_container_add(GTK_CONTAINER(productos), scroll);

        gtk_widget_show_all(dialog);

        gtk_dialog_run(GTK_DIALOG(dialog));

        gtk_widget_destroy(dialog);

    }
    else
        MensajeError(boton,"DEBE REGISTRAR CLIENTES O REGISTRAR VENTAS");
}
// generartotalidad

void Totalidad(int num,int param){
    float total [4];
    for (int i = 0; i < 4;i++){
        total[i] = 0;
    }

    switch (param){
        case 0:
            for (int i = 0; i < *ventas;i++){
                if (num == vector_venta[i].dia){
                    int cant = vector_venta[i].cantidad;
                    for (int j = 0; j < cant;j++){
                        total[0] += vector_venta[i].productos[j].bolivares;
                        total[1] += vector_venta[i].productos[j].dolares;
                        total[2] += vector_venta[i].productos[j].euros;
                        total[3] += vector_venta[i].productos[j].pesos;
                    }
                }
            }
        break;

        case 1:
            for (int i = 0; i < *ventas;i++){
                if (num == vector_venta[i].semana){
                    int cant = vector_venta[i].cantidad;
                    for (int j = 0; j < cant;j++){
                        total[0] += vector_venta[i].productos[j].bolivares;
                        total[1] += vector_venta[i].productos[j].dolares;
                        total[2] += vector_venta[i].productos[j].euros;
                        total[3] += vector_venta[i].productos[j].pesos;
                    }
                }
            }
        break;

        case 2:
            for (int i = 0; i < *ventas;i++){
                if (num == vector_venta[i].mes){
                    int cant = vector_venta[i].cantidad;
                    for (int j = 0; j < cant;j++){
                        total[0] += vector_venta[i].productos[j].bolivares;
                        total[1] += vector_venta[i].productos[j].dolares;
                        total[2] += vector_venta[i].productos[j].euros;
                        total[3] += vector_venta[i].productos[j].pesos;
                    }
                }
            }
        break;
    }
    GenerarTotalidad(total);
}

void TotalDiario (GtkButton *boton){
    GtkWidget *dialog = gtk_dialog_new_with_buttons("Seleccionar Dia",
                                                   GTK_WINDOW(ventana),
                                                   GTK_DIALOG_MODAL,
                                                   "Aceptar",
                                                   GTK_RESPONSE_ACCEPT,
                                                   "Cancelar",
                                                   GTK_RESPONSE_CANCEL,
                                                   NULL);
    GtkWidget *combo = gtk_combo_box_text_new();

    for (int i = 0; i < *ventas; i++) {
        char dia[20];
        snprintf(dia, sizeof(dia), "%02d",
                 vector_venta[i].dia);

        bool existe = false;

        for (int j = 0; j < i; j++) {
            char dia_a[20];
            snprintf(dia_a, sizeof(dia_a), "%02d",
                     vector_venta[j].dia);
            if (strcmp(dia, dia_a) == 0) {
                existe = TRUE;
                break;
            }
        }

        if (!existe) {
            gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), dia);
        }
    }

    gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);

    GtkWidget *contenido = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_box_pack_start(GTK_BOX(contenido), combo, true, true, 0);


    gtk_widget_show_all(dialog);

    gint respuesta = gtk_dialog_run(GTK_DIALOG(dialog));

    if (respuesta == GTK_RESPONSE_ACCEPT) {
        int indice = gtk_combo_box_get_active(GTK_COMBO_BOX(combo));

        if (indice >= 0) {
            gchar *texto = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(combo));

            if (texto != NULL) {
                int dia= atoi(texto);
                Totalidad(dia,0);
            }
        }
    }
    gtk_widget_destroy(dialog);
}

void TotalSemanal (GtkButton *boton){
    GtkWidget *dialog = gtk_dialog_new_with_buttons("Seleccionar Semana",
                                                   GTK_WINDOW(ventana),
                                                   GTK_DIALOG_MODAL,
                                                   "Aceptar",
                                                   GTK_RESPONSE_ACCEPT,
                                                   "Cancelar",
                                                   GTK_RESPONSE_CANCEL,
                                                   NULL);
    GtkWidget *combo = gtk_combo_box_text_new();

    for (int i = 0; i < *ventas; i++) {
        char semana[20];
        snprintf(semana, sizeof(semana), "%02d",
                 vector_venta[i].semana);

        bool existe = false;

        for (int j = 0; j < i; j++) {
            char semana_a[20];
            snprintf(semana_a, sizeof(semana_a), "%02d",
                     vector_venta[j].semana);
            if (strcmp(semana,semana_a) == 0) {
                existe = true;
                break;
            }
        }

        if (!existe) {
            gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo),semana);
        }
    }

    gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);

    GtkWidget *contenido = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_box_pack_start(GTK_BOX(contenido), combo, true, true, 0);


    gtk_widget_show_all(dialog);

    gint respuesta = gtk_dialog_run(GTK_DIALOG(dialog));

    if (respuesta == GTK_RESPONSE_ACCEPT) {
        int indice = gtk_combo_box_get_active(GTK_COMBO_BOX(combo));
        if (indice >= 0) {
            gchar *texto = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(combo));
            if (texto != NULL) {
                int sem = atoi(texto);
                Totalidad(sem,1);
            }
        }
    }
    gtk_widget_destroy(dialog);
}

void TotalMensual (GtkButton *boton){
    GtkWidget *dialog = gtk_dialog_new_with_buttons("Seleccionar Mes",
                                                   GTK_WINDOW(ventana),
                                                   GTK_DIALOG_MODAL,
                                                   "Aceptar",
                                                   GTK_RESPONSE_ACCEPT,
                                                   "Cancelar",
                                                   GTK_RESPONSE_CANCEL,
                                                   NULL);
    GtkWidget *combo = gtk_combo_box_text_new();

    for (int i = 0; i < *ventas; i++) {
        char mes[20];
        snprintf(mes, sizeof(mes), "%02d",
                 vector_venta[i].mes);

        bool existe = false;

        for (int j = 0; j < i; j++) {
            char mes_a[20];
            snprintf(mes_a, sizeof(mes_a), "%02d",
                     vector_venta[j].mes);
            if (strcmp(mes,mes_a) == 0) {
                existe = true;
                break;
            }
        }

        if (!existe) {
            gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo),mes);
        }
    }

    gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);

    GtkWidget *contenido = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_box_pack_start(GTK_BOX(contenido), combo, true, true, 0);


    gtk_widget_show_all(dialog);

    gint respuesta = gtk_dialog_run(GTK_DIALOG(dialog));

    if (respuesta == GTK_RESPONSE_ACCEPT) {
        int indice = gtk_combo_box_get_active(GTK_COMBO_BOX(combo));
        if (indice >= 0) {
            gchar *texto = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(combo));
            if (texto != NULL) {
                int mes = atoi(texto);
                Totalidad(mes,2);
            }
        }
    }
    gtk_widget_destroy(dialog);
}

void TotalidadVentas2 (GtkNotebook *notebook, PangoFontDescription* fuente){
    if (nt[22]){
        GtkWidget *grid = gtk_grid_new();
        GtkWidget *titulo = gtk_label_new("TOTALIDAD DE VENTAS");
        GtkWidget *diaria = gtk_button_new_with_label("TOTALIDAD DIARIA");
        GtkWidget *semanal = gtk_button_new_with_label("TOTALIDAD SEMANAL");
        GtkWidget *mensual = gtk_button_new_with_label("TOTALIDAD MENSUAL");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(titulo,fuente);

        gtk_grid_attach(grid,titulo,0,0,1,1);
        gtk_grid_attach(grid,diaria,0,1,1,1);
        gtk_grid_attach(grid,semanal,0,2,1,1);
        gtk_grid_attach(grid,mensual,0,3,1,1);
        gtk_grid_attach(grid,regreso,0,4,1,1);

        gtk_grid_set_row_spacing(grid,40);
        gtk_widget_set_halign(grid,GTK_ALIGN_CENTER);

        g_signal_connect(diaria,"clicked",G_CALLBACK(TotalDiario),NULL);
        g_signal_connect(semanal,"clicked",G_CALLBACK(TotalSemanal),NULL);
        g_signal_connect(mensual,"clicked",G_CALLBACK(TotalMensual),NULL);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);


        gtk_notebook_append_page(notebook,grid,gtk_label_new("TOTAL VENTAS"));
        gtk_widget_show_all(grid);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[22] = false;
    }
}

void TotalidadVentas (GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");

    if (!hayventa)
        MensajeError(boton,"NO SE PUEDE VER ESTE REPORTE SI NO HAY VENTAS");
    else
        TotalidadVentas2 (notebook,fuente);
}


void Reportes(GtkNotebook *notebook,PangoFontDescription *fuente){
    if (nt[9]){
        int param = 2;
        GtkWidget *grid_rep = gtk_grid_new();
        GtkWidget *texto = gtk_label_new("MENU REPORTES");
        GtkWidget *trabajadores = gtk_button_new_with_label("TRABAJADORES DEL HIPERMERCADO");
        GtkWidget *clientes = gtk_button_new_with_label("CLIENTES CON COMPRAS REALIZADAS");
        GtkWidget *producto = gtk_button_new_with_label("PRODUCTO MAS VENDIDO");
        GtkWidget *ventas = gtk_button_new_with_label("TOTALIDAD DE VENTAS");
        GtkWidget *facturas = gtk_button_new_with_label("DETALLES DE LAS ULTIMAS 10 FACTURAS");
        GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
        pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
        gtk_widget_modify_font(texto,fuente);

        gtk_grid_attach(GTK_GRID(grid_rep),texto,0,0,1,1);
        gtk_grid_attach(GTK_GRID(grid_rep),trabajadores,0,1,1,1);
        gtk_grid_attach(GTK_GRID(grid_rep),clientes,0,2,1,1);
        gtk_grid_attach(GTK_GRID(grid_rep),producto,0,3,1,1);
        gtk_grid_attach(GTK_GRID(grid_rep),ventas,0,4,1,1);
        gtk_grid_attach(GTK_GRID(grid_rep),facturas,0,5,1,1);
        gtk_grid_attach(GTK_GRID(grid_rep),regreso,0,6,1,1);

        g_object_set_data(G_OBJECT(facturas),"param",GINT_TO_POINTER(param));
        g_signal_connect(GTK_BUTTON(ventas),"clicked",G_CALLBACK(TotalidadVentas),notebook);
        g_signal_connect(GTK_BUTTON(trabajadores),"clicked",G_CALLBACK(ConsultarEmpleado),NULL);
        g_signal_connect(GTK_BUTTON(trabajadores),"clicked",G_CALLBACK(ConsultarCaja),NULL);
        g_signal_connect(GTK_BUTTON(producto),"clicked",G_CALLBACK(MasVendido),NULL);
        g_signal_connect(GTK_BUTTON(clientes),"clicked",G_CALLBACK(ClientesConVentas),NULL);
        g_signal_connect(GTK_BUTTON(facturas),"clicked",G_CALLBACK(ConsultarFactura),NULL);
        g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);


        gtk_widget_set_halign(GTK_GRID(grid_rep),GTK_ALIGN_CENTER);
        gtk_grid_set_row_spacing(GTK_GRID(grid_rep),50);

        gtk_notebook_append_page(GTK_NOTEBOOK(notebook),grid_rep,gtk_label_new("REPORTES"));
        gtk_widget_show_all(grid_rep);
        int pag = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook,pag + 1);
        nt[9] = false;
    }
}

void MenuReportes(GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana),"fuente");
    printf ("ACCESO A MENU REPORTES\n");

    Reportes(notebook,fuente);
}

// logica modulo 7 reportes

void LogicaPrincipal (GtkNotebook *notebook,PangoFontDescription *fuente){
    // esta variable valida que solo se genere una notebook por menu para que no se generen mas
    // con los clicks que se les de
    if (nt[0]){
    GtkWidget *pagina = gtk_grid_new();
    GtkWidget *menu = gtk_label_new ("MENU PRINCIPAL");

    GtkWidget *productos = gtk_button_new_with_label("PRODUCTOS");
    GtkWidget *empleados = gtk_button_new_with_label ("EMPLEADOS");
    GtkWidget *ventas = gtk_button_new_with_label ("VENTAS");
    GtkWidget *facturas = gtk_button_new_with_label("FACTURAS");
    GtkWidget *clientes = gtk_button_new_with_label("CLIENTES");
    GtkWidget *cajas = gtk_button_new_with_label("CAJAS");
    GtkWidget *reportes = gtk_button_new_with_label("REPORTES");
    GtkWidget *mensaje = gtk_label_new("SELECCIONE EL ELEMENTO A VISUALIZAR");
    GtkWidget *regreso = gtk_button_new_with_label("REGRESAR");
    printf ("MENU PRINCIPAL\n\n");


    pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
    gtk_widget_modify_font(menu,fuente);
    pango_font_description_set_size(fuente, EstablecerFuente(2) * PANGO_SCALE);
    gtk_widget_modify_font(mensaje,fuente);

    g_signal_connect(GTK_BUTTON(productos),"clicked",G_CALLBACK(MenuProducto),notebook);
    g_signal_connect(GTK_BUTTON(empleados),"clicked",G_CALLBACK(MenuEmpleado),notebook);
    g_signal_connect(GTK_BUTTON(ventas),"clicked",G_CALLBACK(MenuVentas),notebook);
    g_signal_connect(GTK_BUTTON(facturas),"clicked",G_CALLBACK(MenuFacturas),notebook);
    g_signal_connect(GTK_BUTTON(clientes),"clicked",G_CALLBACK(MenuClientes),notebook);
    g_signal_connect(GTK_BUTTON(cajas),"clicked",G_CALLBACK(MenuCajas),notebook);
    g_signal_connect(GTK_BUTTON(reportes),"clicked",G_CALLBACK(MenuReportes),notebook);

    gtk_grid_attach(GTK_GRID(pagina),menu,0,0,1,1);
    gtk_grid_attach(GTK_GRID(pagina),mensaje,0,1,1,1);
    gtk_grid_attach(GTK_GRID(pagina),productos,0,2,1,1);
    gtk_grid_attach(GTK_GRID(pagina),empleados,0,3,1,1);
    gtk_grid_attach(GTK_GRID(pagina),ventas,0,4,1,1);
    gtk_grid_attach(GTK_GRID(pagina),clientes,0,5,1,1);
    gtk_grid_attach(GTK_GRID(pagina),cajas,0,6,1,1);
    gtk_grid_attach(GTK_GRID(pagina),facturas,0,7,1,1);
    gtk_grid_attach(GTK_GRID(pagina),reportes,0,8,1,1);
    gtk_grid_attach(GTK_GRID(pagina),regreso,0,9,1,1);
    gtk_widget_set_halign(GTK_GRID(pagina),GTK_ALIGN_CENTER);
    gtk_grid_set_row_spacing(GTK_GRID(pagina),20);

    g_signal_connect(GTK_BUTTON(regreso),"clicked",G_CALLBACK(Cerrar),notebook);


    gtk_notebook_append_page(GTK_NOTEBOOK(notebook),pagina,gtk_label_new("LOGICA PRINCIPAL"));
    gtk_widget_show_all(pagina);
    int pag = gtk_notebook_get_current_page(notebook);
    gtk_notebook_set_current_page(notebook,pag + 1);

    nt[0] = false;
    }
}

void IngresarMenu (GtkButton *boton, gpointer data){
    GtkWidget *notebook = GTK_NOTEBOOK(data);
    GtkWidget *ventana = gtk_widget_get_toplevel(GTK_WIDGET(notebook));

    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana), "fuente");
    LogicaPrincipal(notebook,fuente);
}

void MostrarCreditos (GtkButton *boton, gpointer data){
    GtkWidget *dialog = gtk_dialog_new_with_buttons("CREDITOS",
                                                    GTK_WINDOW(gtk_widget_get_toplevel(ventana)),
                                                    GTK_DIALOG_MODAL,
                                                    "Cerrar",
                                                    GTK_RESPONSE_CLOSE,
                                                    NULL);

    GtkWidget *imagen = gtk_image_new_from_file("integrantes/josue.png");
    GtkWidget *imagen2 = gtk_image_new_from_file("integrantes/edel.png");
    GtkWidget *imagen3 = gtk_image_new_from_file("integrantes/axel.png");
    GtkWidget *imagen4 = gtk_image_new_from_file("integrantes/luis.png");
    GtkWidget *imagen5 = gtk_image_new_from_file("integrantes/santiago.png");
    GtkWidget *vbox = gtk_vbox_new(false,10);
    GtkWidget *hbox = gtk_hbox_new(false,15);
    GtkWidget *hbox2 = gtk_hbox_new (false,15);
    GtkWidget *contenido = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    GtkWidget *mensaje = gtk_label_new("AUTORES");
    GtkWidget *integrante1 = gtk_label_new("Josue Medina");
    GtkWidget *integrante2 = gtk_label_new("Edel Jimenez");
    GtkWidget *integrante3 = gtk_label_new("Axel Estrada");
    GtkWidget *integrante4 = gtk_label_new("Luis Leon");
    GtkWidget *integrante5 = gtk_label_new("Santiago Bolivar");
    PangoFontDescription *fuente = g_object_get_data(G_OBJECT(ventana), "fuente");
    gtk_container_add(GTK_HBOX(hbox),imagen);
    gtk_container_add(GTK_HBOX(hbox),imagen2);
    gtk_container_add(GTK_HBOX(hbox),imagen3);
    gtk_container_add(GTK_HBOX(hbox),imagen4);
    gtk_container_add(GTK_HBOX(hbox),imagen5);

    gtk_container_add(GTK_HBOX(hbox2),integrante1);
    gtk_container_add(GTK_HBOX(hbox2),integrante2);
    gtk_container_add(GTK_HBOX(hbox2),integrante3);
    gtk_container_add(GTK_HBOX(hbox2),integrante4);
    gtk_container_add(GTK_HBOX(hbox2),integrante5);


    gtk_container_add(GTK_VBOX(vbox),hbox);
    gtk_container_add(GTK_VBOX(vbox),hbox2);

    pango_font_description_set_size(fuente, EstablecerFuente(0) * PANGO_SCALE);
    gtk_widget_modify_font(mensaje,fuente);
    pango_font_description_set_size(fuente, EstablecerFuente(2) * PANGO_SCALE);
    gtk_widget_modify_font(integrante1,fuente);
    gtk_widget_modify_font(integrante2,fuente);
    gtk_widget_modify_font(integrante3,fuente);
    gtk_widget_modify_font(integrante4,fuente);
    gtk_widget_modify_font(integrante5,fuente);

    gtk_container_add(GTK_CONTAINER(contenido),mensaje);
    gtk_container_add(GTK_CONTAINER(contenido),vbox);

    gtk_widget_show_all(dialog);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

void Inicializacion(GtkWidget** ventana, PangoFontDescription** fuente, int dim, GtkWidget** notebook) {
    *notebook = gtk_notebook_new();
    *fuente = pango_font_description_new();
    *ventana = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    GtkWidget *grid_p = gtk_grid_new();
    GtkWidget *ingresar = gtk_button_new_with_label("INGRESAR");
    GtkWidget *salir = gtk_button_new_with_label("SALIR");
    GtkWidget *titulo = gtk_label_new("HIPERMERCADO CACHAMAY");
    GtkWidget *derechos = gtk_label_new("C.A 2024-2025");
    GtkWidget *rif = gtk_label_new("RIF: J - 123456789");
    GtkWidget *contacto = gtk_label_new("CONTACTO: 0414-0463588");
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    GtkWidget *creditos = gtk_button_new_with_label("CREDITOS");
    GtkWidget *hbox = gtk_hbox_new(true,10);
    GtkWidget *vbox = gtk_vbox_new(true,5);
    gtk_window_set_title(GTK_WINDOW(*ventana), "HIPERMERCADO CACHAMAY");
    gtk_window_maximize(GTK_WINDOW(*ventana));
    gtk_window_set_position(GTK_WINDOW(*ventana), GTK_WIN_POS_CENTER);
    g_signal_connect(G_OBJECT(*ventana), "destroy", G_CALLBACK(gtk_main_quit), NULL);
    gtk_notebook_set_show_tabs(GTK_NOTEBOOK(*notebook),false);

    GdkPixbuf *icono = gdk_pixbuf_new_from_file("assets/logotipo.png", NULL);
    gtk_window_set_icon(GTK_WINDOW(*ventana), icono);
    g_object_unref(icono);


    GtkWidget *imagen = gtk_image_new_from_file("assets/menu.png");

    g_object_set_data(G_OBJECT(*ventana),"fuente", *fuente);

    PangoFontDescription *fuentes1 = pango_font_description_from_string("Cantarell Ultra-Bold 60");
    gtk_widget_override_font(titulo, fuentes1);

    PangoFontDescription *fuentes = pango_font_description_from_string("Arial Bold 20");
    gtk_widget_override_font(derechos, fuentes);
    gtk_widget_override_font(rif, fuentes);
    gtk_widget_override_font(contacto, fuentes);
    pango_font_description_free(fuentes);

    gtk_grid_attach(GTK_GRID(grid_p),titulo, 0,0,1,1);

    gtk_container_add(GTK_BOX(vbox),ingresar);
    gtk_container_add(GTK_BOX(vbox),creditos);
    gtk_container_add(GTK_BOX(vbox),salir);
    gtk_container_add(GTK_BOX(vbox),contacto);
    gtk_container_add(GTK_BOX(vbox),rif);
    gtk_container_add(GTK_BOX(vbox),derechos);
    gtk_container_add(GTK_BOX(hbox),imagen);
    gtk_container_add(GTK_BOX(hbox),vbox);


    g_signal_connect(GTK_BUTTON(ingresar),"clicked",G_CALLBACK(IngresarMenu),*notebook);
    g_signal_connect(GTK_BUTTON(creditos),"clicked",G_CALLBACK(MostrarCreditos),NULL);
    g_signal_connect(GTK_BUTTON(salir),"clicked",G_CALLBACK(gtk_main_quit),NULL);

    gtk_grid_set_row_spacing(GTK_GRID(grid_p),80);
    gtk_widget_set_halign(grid_p, GTK_ALIGN_CENTER);
    gtk_grid_attach(GTK_GRID(grid_p),hbox,0,1,1,1);

    gtk_notebook_append_page(GTK_NOTEBOOK(*notebook), grid_p, gtk_label_new("MENU"));
    gtk_container_add(GTK_WINDOW(*ventana), *notebook);

    gtk_widget_show_all(*ventana);
}

void Cierre (void){
    printf("\nPROYECTO ELABORADO POR:\n\n");
    printf ("Bolivar Santiago\n");
    printf ("Estrada Axel\n");
    printf ("Jimenez Edel\n");
    printf ("Leon Luis\n");
    printf ("Medina Josue\n");
    printf("\n\nGRACIAS POR PREFERIRNOS\n");
    printf("HIPERMERCADO CACHAMAY C.A\n");
}
