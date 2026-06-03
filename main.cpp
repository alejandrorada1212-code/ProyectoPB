#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <map>
#include <algorithm>
#include <stdexcept>
#include <cstdio>

using namespace std;

// =========================
// STRUCTS BASE DEL PROYECTO
// =========================

struct Producto {
    int id;
    string nombre;
    double precio;
};

struct ItemCarrito {
    Producto producto;
    int cantidad;
};

struct Usuario {
    int id;
    string nombre;
    bool tieneBono;
};

struct Carrito {
    int idCarrito;
    int idUsuario;
    vector<ItemCarrito> items;
    bool pagado;
};

struct OrdenDeCompra {
    int idOrden;
    Usuario usuario;
    vector<ItemCarrito> productos;
    double subtotal;
    double impuestos;
    double envio;
    double descuento;
    double total;
};

struct VentaProducto {
    int idProducto;
    string nombreProducto;
    int cantidadVendida;
    vector<int> ordenes;
};


// =========================
// FUNCIONES AUXILIARES
// =========================

Usuario* buscarUsuario(vector<Usuario>& usuarios, int idUsuario) {
    for (int i = 0; i < (int)usuarios.size(); i++) {
        if (usuarios[i].id == idUsuario) {
            return &usuarios[i];
        }
    }
    return NULL;
}

Producto* buscarProducto(vector<Producto>& productos, int idProducto) {
    for (int i = 0; i < (int)productos.size(); i++) {
        if (productos[i].id == idProducto) {
            return &productos[i];
        }
    }
    return NULL;
}

Carrito* buscarCarrito(vector<Carrito>& carritos, int idCarrito) {
    for (int i = 0; i < (int)carritos.size(); i++) {
        if (carritos[i].idCarrito == idCarrito) {
            return &carritos[i];
        }
    }
    return NULL;
}

double calcularSubtotalCarrito(Carrito carrito) {
    double subtotal = 0;

    for (int i = 0; i < (int)carrito.items.size(); i++) {
        subtotal += carrito.items[i].producto.precio * carrito.items[i].cantidad;
    }

    return subtotal;
}

void mostrarLinea() {
    cout << "----------------------------------------------" << endl;
}
// =========================
// PUNTO 1 - PEDRO LEON
// Listar productos del carrito por usuario
// Un usuario no puede tener mas de 2 carritos activos
// =========================

int obtenerCantidadCarritosActivos(vector<Carrito> carritos, int idUsuario) {
    int totalActivos = 0;

    for (int i = 0; i < (int)carritos.size(); i++) {
        bool mismoUsuario = (carritos[i].idUsuario == idUsuario);
        bool carritoActivo = (carritos[i].pagado == false);

        if (mismoUsuario && carritoActivo) {
            totalActivos++;
        }
    }

    return totalActivos;
}

void crearCarrito(vector<Carrito>& carritos,
                  vector<Usuario>& usuarios,
                  int& siguienteCarrito,
                  int idUsuario) {

    Usuario* usuario = buscarUsuario(usuarios, idUsuario);

    if (usuario == NULL) {
        throw runtime_error("Usuario inexistente.");
    }

    int cantidadActivos = obtenerCantidadCarritosActivos(carritos, idUsuario);

    if (cantidadActivos >= 2) {
        throw runtime_error("Limite alcanzado: solo se permiten 2 carritos activos.");
    }

    Carrito carritoNuevo;

    carritoNuevo.idCarrito = siguienteCarrito;
    carritoNuevo.idUsuario = idUsuario;
    carritoNuevo.pagado = false;

    carritos.push_back(carritoNuevo);

    cout << endl;
    cout << "Carrito #" << siguienteCarrito
         << " creado para "
         << usuario->nombre << endl;

    siguienteCarrito++;
}

void agregarProductoAlCarrito(vector<Carrito>& carritos,
                              vector<Producto>& productos,
                              int idCarrito,
                              int idProducto,
                              int cantidad) {

    if (cantidad <= 0) {
        throw runtime_error("Cantidad invalida.");
    }

    Carrito* carrito = buscarCarrito(carritos, idCarrito);
    Producto* producto = buscarProducto(productos, idProducto);

    if (carrito == NULL) {
        throw runtime_error("Carrito no encontrado.");
    }

    if (producto == NULL) {
        throw runtime_error("Producto no encontrado.");
    }

    if (carrito->pagado) {
        throw runtime_error("No se puede editar un carrito pagado.");
    }

    bool actualizado = false;

    for (int i = 0; i < (int)carrito->items.size(); i++) {

        if (carrito->items[i].producto.id == idProducto) {
            carrito->items[i].cantidad =
                carrito->items[i].cantidad + cantidad;

            actualizado = true;

            cout << "Cantidad modificada para "
                 << producto->nombre << endl;

            break;
        }
    }

    if (!actualizado) {
        ItemCarrito nuevoItem;

        nuevoItem.producto = *producto;
        nuevoItem.cantidad = cantidad;

        carrito->items.push_back(nuevoItem);

        cout << "Nuevo producto agregado: "
             << producto->nombre << endl;
    }
}

void listarProductosCarritoPorUsuario(vector<Carrito> carritos,
                                      vector<Usuario> usuarios,
                                      int idUsuario) {

    Usuario usuario;
    bool usuarioValido = false;

    for (int i = 0; i < (int)usuarios.size(); i++) {
        if (usuarios[i].id == idUsuario) {
            usuario = usuarios[i];
            usuarioValido = true;
            break;
        }
    }

    if (!usuarioValido) {
        cout << "Usuario no registrado." << endl;
        return;
    }

    cout << endl;
    cout << "====== CONSULTA DE CARRITOS ======" << endl;
    mostrarLinea();
    cout << "Cliente: "
         << usuario.nombre
         << " (ID "
         << usuario.id
         << ")" << endl;
    mostrarLinea();

    bool existenCarritos = false;

    for (int i = 0; i < (int)carritos.size(); i++) {

        if (carritos[i].idUsuario == idUsuario) {

            existenCarritos = true;

            cout << endl;
            cout << "[ CARRITO "
                 << carritos[i].idCarrito
                 << " ]" << endl;

            if (carritos[i].pagado) {
                cout << "Estado: FINALIZADO" << endl;
            } else {
                cout << "Estado: ACTIVO" << endl;
            }

            if (carritos[i].items.empty()) {

                cout << "No existen productos en este carrito." << endl;

            } else {

                double subtotal = 0;

                for (int j = 0; j < (int)carritos[i].items.size(); j++) {

                    ItemCarrito item = carritos[i].items[j];

                    double totalItem =
                        item.producto.precio * item.cantidad;

                    subtotal += totalItem;

                    cout << endl;
                    cout << "Producto: "
                         << item.producto.nombre << endl;

                    cout << "Codigo: "
                         << item.producto.id << endl;

                    cout << "Cantidad: "
                         << item.cantidad << endl;

                    cout << "Valor unitario: $"
                         << item.producto.precio << endl;

                    cout << "Valor acumulado: $"
                         << totalItem << endl;

                    mostrarLinea();
                }

                cout << "Subtotal carrito: $"
                     << subtotal << endl;
            }
        }
    }

    if (!existenCarritos) {
        cout << "El usuario aun no tiene carritos asociados." << endl;
    }
}



// =========================
// PUNTO 2 - LUIS EL PECHICHON
// Generar orden de compra en archivo .txt
// =========================

OrdenDeCompra crearOrdenDeCompra(int& siguienteOrden, Usuario usuario, Carrito carrito, double envio) {
    OrdenDeCompra orden;

    orden.idOrden = siguienteOrden;
    orden.usuario = usuario;
    orden.productos = carrito.items;

    double subtotalCalculado = calcularSubtotalCarrito(carrito);

    orden.subtotal = subtotalCalculado;
    orden.impuestos = subtotalCalculado * 0.19;
    orden.envio = envio;

    if (usuario.tieneBono) {
        orden.descuento = subtotalCalculado * 0.50;
    } else {
        orden.descuento = 0;
    }

    orden.total = orden.subtotal + orden.impuestos + orden.envio - orden.descuento;

    siguienteOrden++;

    return orden;
}

void guardarOrdenEnTxt(OrdenDeCompra orden) {
    char nombreArchivo[80];
    sprintf(nombreArchivo, "orden_compra_%d.txt", orden.idOrden);

    ofstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        throw runtime_error("No fue posible crear el archivo de la orden.");
    }

    archivo << fixed << setprecision(2);

    archivo << "==============================================" << endl;
    archivo << "              ORDEN DE COMPRA                 " << endl;
    archivo << "==============================================" << endl;
    archivo << "Numero de orden: " << orden.idOrden << endl;
    archivo << "Usuario: " << orden.usuario.id << " - " << orden.usuario.nombre << endl;
    archivo << "==============================================" << endl;
    archivo << endl;

    archivo << "DETALLE DE PRODUCTOS" << endl;
    archivo << "----------------------------------------------" << endl;

    for (int i = 0; i < (int)orden.productos.size(); i++) {
        double totalProducto = orden.productos[i].producto.precio * orden.productos[i].cantidad;

        archivo << "Producto ID: " << orden.productos[i].producto.id << endl;
        archivo << "Nombre: " << orden.productos[i].producto.nombre << endl;
        archivo << "Cantidad comprada: " << orden.productos[i].cantidad << endl;
        archivo << "Precio unitario: $" << orden.productos[i].producto.precio << endl;
        archivo << "Total producto: $" << totalProducto << endl;
        archivo << "----------------------------------------------" << endl;
    }

    archivo << endl;
    archivo << "RESUMEN DE PAGO" << endl;
    archivo << "----------------------------------------------" << endl;
    archivo << "Subtotal: $" << orden.subtotal << endl;
    archivo << "Impuestos IVA 19%: $" << orden.impuestos << endl;
    archivo << "Costo de envio: $" << orden.envio << endl;
    archivo << "Descuento aplicado: $" << orden.descuento << endl;
    archivo << "TOTAL A PAGAR: $" << orden.total << endl;
    archivo << "==============================================" << endl;

    archivo.close();

    cout << "Orden guardada en archivo: " << nombreArchivo << endl;
}

void guardarCarritoEnTxt(Carrito carrito, Usuario usuario) {
    char nombreArchivo[120];
    sprintf(nombreArchivo, "reporte_carrito_usuario_%d_%d.txt", usuario.id, carrito.idCarrito);

    ofstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        throw runtime_error("No fue posible crear el archivo del carrito.");
    }

    archivo << fixed << setprecision(2);

    archivo << "==============================================" << endl;
    archivo << "              REPORTE DE CARRITO              " << endl;
    archivo << "==============================================" << endl;
    archivo << "Carrito ID: " << carrito.idCarrito << endl;
    archivo << "Usuario: " << usuario.id << " - " << usuario.nombre << endl;
    archivo << "Estado: " << (carrito.pagado ? "Pagado" : "Pendiente") << endl;
    archivo << "Bono 50% disponible: " << (usuario.tieneBono ? "SI" : "NO") << endl;
    archivo << "==============================================" << endl;
    archivo << endl;

    archivo << "PRODUCTOS DEL CARRITO" << endl;
    archivo << "----------------------------------------------" << endl;

    if (carrito.items.size() == 0) {
        archivo << "El carrito no tiene productos registrados." << endl;
    }

    for (int i = 0; i < (int)carrito.items.size(); i++) {
        double totalProducto = carrito.items[i].producto.precio * carrito.items[i].cantidad;

        archivo << "Producto ID: " << carrito.items[i].producto.id << endl;
        archivo << "Nombre: " << carrito.items[i].producto.nombre << endl;
        archivo << "Cantidad: " << carrito.items[i].cantidad << endl;
        archivo << "Valor unitario: $" << carrito.items[i].producto.precio << endl;
        archivo << "Valor total producto: $" << totalProducto << endl;
        archivo << "----------------------------------------------" << endl;
    }

    archivo << "Subtotal del carrito: $" << calcularSubtotalCarrito(carrito) << endl;

    if (usuario.tieneBono) {
        archivo << "Observacion: este usuario tiene bono del 50% para esta compra." << endl;
    }

    archivo << "==============================================" << endl;

    archivo.close();

    cout << "Carrito guardado en archivo: " << nombreArchivo << endl;
}

void pagarCarrito(vector<Carrito>& carritos,
                  vector<Usuario>& usuarios,
                  vector<OrdenDeCompra>& ordenes,
                  int& siguienteOrden,
                  int idCarrito) {

    Carrito* carrito = buscarCarrito(carritos, idCarrito);

    if (carrito == NULL) {
        throw runtime_error("Carrito no encontrado para pago.");
    }

    if (carrito->pagado) {
        throw runtime_error("Este carrito ya fue pagado anteriormente.");
    }

    if (carrito->items.size() == 0) {
        throw runtime_error("No se puede pagar un carrito sin productos.");
    }

    Usuario* usuario = buscarUsuario(usuarios, carrito->idUsuario);

    if (usuario == NULL) {
        throw runtime_error("No se encontro el usuario asociado al carrito.");
    }

    double valorEnvio = 12000;
    bool teniaBonoAntesDelPago = usuario->tieneBono;

    OrdenDeCompra orden = crearOrdenDeCompra(
        siguienteOrden,
        *usuario,
        *carrito,
        valorEnvio
    );

    carrito->pagado = true;

    if (teniaBonoAntesDelPago) {
        usuario->tieneBono = false;
    }

    ordenes.push_back(orden);

    guardarOrdenEnTxt(orden);

    cout << endl;
    cout << "Pago realizado correctamente." << endl;
    cout << "Orden generada: #" << orden.idOrden << endl;
    cout << "Total pagado: $" << fixed << setprecision(2) << orden.total << endl;
    }

// =========================
// PUNTO 3 - ALEJANDRO RADA
// Listar productos mas vendidos
// =========================

void agregarVentaProducto(map<int, VentaProducto>& ventas, ItemCarrito item, int idOrden) {
    int idProducto = item.producto.id;

    if (ventas.find(idProducto) == ventas.end()) {
        VentaProducto venta;
        venta.idProducto = item.producto.id;
        venta.nombreProducto = item.producto.nombre;
        venta.cantidadVendida = 0;
        ventas[idProducto] = venta;
    }

    ventas[idProducto].cantidadVendida += item.cantidad;
    ventas[idProducto].ordenes.push_back(idOrden);
}

bool compararVentas(VentaProducto a, VentaProducto b) {
    return a.cantidadVendida > b.cantidadVendida;
}

void listarProductosMasVendidos(vector<OrdenDeCompra> ordenes) {
    map<int, VentaProducto> ventas;

    for (int i = 0; i < (int)ordenes.size(); i++) {
        for (int j = 0; j < (int)ordenes[i].productos.size(); j++) {
            agregarVentaProducto(ventas, ordenes[i].productos[j], ordenes[i].idOrden);
        }
    }

    vector<VentaProducto> ranking;

    for (map<int, VentaProducto>::iterator it = ventas.begin(); it != ventas.end(); it++) {
        ranking.push_back(it->second);
    }

    sort(ranking.begin(), ranking.end(), compararVentas);

    cout << endl;
    cout << "PRODUCTOS MAS VENDIDOS" << endl;
    mostrarLinea();

    if (ranking.size() == 0) {
        cout << "No hay ventas registradas." << endl;
        return;
    }

    for (int i = 0; i < (int)ranking.size(); i++) {
        cout << "ID producto: " << ranking[i].idProducto << endl;
        cout << "Nombre: " << ranking[i].nombreProducto << endl;
        cout << "Cantidad vendida: " << ranking[i].cantidadVendida << endl;
        cout << "Ordenes donde se vendio: ";

        for (int j = 0; j < (int)ranking[i].ordenes.size(); j++) {
            cout << "#" << ranking[i].ordenes[j] << " ";
        }

        cout << endl;
        mostrarLinea();
    }
}


// =========================
// PUNTO 4 - ALEJANDRO RADA
// Ganancias y bono del 50%
// =========================

void listarGananciasPlataforma(vector<OrdenDeCompra> ordenes) {
    double subtotalGeneral = 0;
    double impuestosGeneral = 0;
    double envioGeneral = 0;
    double descuentosGeneral = 0;
    double totalGeneral = 0;

    for (int i = 0; i < (int)ordenes.size(); i++) {
        subtotalGeneral += ordenes[i].subtotal;
        impuestosGeneral += ordenes[i].impuestos;
        envioGeneral += ordenes[i].envio;
        descuentosGeneral += ordenes[i].descuento;
        totalGeneral += ordenes[i].total;
    }

    cout << endl;
    cout << "GANANCIAS DE LA PLATAFORMA" << endl;
    mostrarLinea();
    cout << fixed << setprecision(2);
    cout << "Subtotal de todas las ordenes: $" << subtotalGeneral << endl;
    cout << "Impuestos de todas las ordenes: $" << impuestosGeneral << endl;
    cout << "Envios cobrados: $" << envioGeneral << endl;
    cout << "Descuentos aplicados: $" << descuentosGeneral << endl;
    cout << "Total de todas las ordenes: $" << totalGeneral << endl;
}

void aplicarBonoSiOrdenSuperaValor(vector<Usuario>& usuarios, OrdenDeCompra orden, double valorMinimo) {
    if (orden.total > valorMinimo) {
        Usuario* usuario = buscarUsuario(usuarios, orden.usuario.id);

        if (usuario != NULL) {
            usuario->tieneBono = true;

            cout << endl;
            cout << "BONO ENTREGADO" << endl;
            mostrarLinea();
            cout << "La orden #" << orden.idOrden << " supero el valor de $" << valorMinimo << endl;
            cout << "Usuario beneficiado: " << usuario->nombre << endl;
            cout << "Bono para proximo carrito: 50%" << endl;
        }
    }
}

void revisarBonosPorOrdenes(vector<Usuario>& usuarios, vector<OrdenDeCompra> ordenes, double valorMinimo) {
    for (int i = 0; i < (int)ordenes.size(); i++) {
        aplicarBonoSiOrdenSuperaValor(usuarios, ordenes[i], valorMinimo);
    }
}


// =========================
// DATOS DE PRUEBA
// =========================

void cargarDatosIniciales(vector<Usuario>& usuarios, vector<Producto>& productos) {
    Usuario u1;
    u1.id = 1;
    u1.nombre = "Pedro Leon";
    u1.tieneBono = false;

    Usuario u2;
    u2.id = 2;
    u2.nombre = "Luis El Pechichon";
    u2.tieneBono = false;

    Usuario u3;
    u3.id = 3;
    u3.nombre = "Alejandro Rada";
    u3.tieneBono = false;

    usuarios.push_back(u1);
    usuarios.push_back(u2);
    usuarios.push_back(u3);

    Producto p1;
    p1.id = 101;
    p1.nombre = "Teclado mecanico";
    p1.precio = 95000;

    Producto p2;
    p2.id = 102;
    p2.nombre = "Mouse gamer";
    p2.precio = 70000;

    Producto p3;
    p3.id = 103;
    p3.nombre = "Monitor 24 pulgadas";
    p3.precio = 520000;

    Producto p4;
    p4.id = 104;
    p4.nombre = "Audifonos";
    p4.precio = 120000;

    Producto p5;
    p5.id = 105;
    p5.nombre = "Base refrigerante";
    p5.precio = 85000;

    productos.push_back(p1);
    productos.push_back(p2);
    productos.push_back(p3);
    productos.push_back(p4);
    productos.push_back(p5);
}

void ejecutarDemostracion() {
    vector<Usuario> usuarios;
    vector<Producto> productos;
    vector<Carrito> carritos;
    vector<OrdenDeCompra> ordenes;

    int siguienteCarrito = 1;
    int siguienteOrden = 1;

    cargarDatosIniciales(usuarios, productos);


    crearCarrito(carritos, usuarios, siguienteCarrito, 1);
    crearCarrito(carritos, usuarios, siguienteCarrito, 2);
    crearCarrito(carritos, usuarios, siguienteCarrito, 3);

    agregarProductoAlCarrito(carritos, productos, 1, 101, 2);
    agregarProductoAlCarrito(carritos, productos, 1, 102, 1);
    agregarProductoAlCarrito(carritos, productos, 1, 103, 1);

    agregarProductoAlCarrito(carritos, productos, 2, 102, 3);
    agregarProductoAlCarrito(carritos, productos, 2, 104, 1);

    agregarProductoAlCarrito(carritos, productos, 3, 101, 1);
    agregarProductoAlCarrito(carritos, productos, 3, 105, 2);

    listarProductosCarritoPorUsuario(carritos, usuarios, 1);
    listarProductosCarritoPorUsuario(carritos, usuarios, 2);
    listarProductosCarritoPorUsuario(carritos, usuarios, 3);

    guardarCarritoEnTxt(carritos[0], usuarios[0]);
    guardarCarritoEnTxt(carritos[1], usuarios[1]);
    guardarCarritoEnTxt(carritos[2], usuarios[2]);

    pagarCarrito(carritos, usuarios, ordenes, siguienteOrden, 1);
    pagarCarrito(carritos, usuarios, ordenes, siguienteOrden, 2);
    pagarCarrito(carritos, usuarios, ordenes, siguienteOrden, 3);

    revisarBonosPorOrdenes(usuarios, ordenes, 150000);

    crearCarrito(carritos, usuarios, siguienteCarrito, 1);
    agregarProductoAlCarrito(carritos, productos, 4, 104, 2);
    guardarCarritoEnTxt(carritos[3], usuarios[0]);
    pagarCarrito(carritos, usuarios, ordenes, siguienteOrden, 4);

    listarProductosMasVendidos(ordenes);
    listarGananciasPlataforma(ordenes);
}


// =========================
// MAIN
// =========================

int main() {
    try {
        ejecutarDemostracion();
    } catch (exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
