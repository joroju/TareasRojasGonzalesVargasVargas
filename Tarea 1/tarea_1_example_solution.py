def operation_selector(num1, num2, op):
    """
    Realiza una operación entre dos números enteros.

    Parámetros:
        num1: Primer número entero.
        num2: Segundo número entero.
        op: Operador (+, -, *, &).

    Retorna:
        Código de estado y resultado de la operación.
    """

    # Validación de los operandos.
    if type(num1) is not int or type(num2) is not int:
        return -50, None

    # Validación del tipo de operador.
    if not isinstance(op, str):
        return -60, None

    # Selección de la operación.
    if op == "+":
        resultado = num1 + num2
    elif op == "-":
        resultado = num1 - num2
    elif op == "*":
        resultado = num1 * num2
    elif op == "&":
        resultado = num1 & num2
    else:
        return -70, None

    return 0, resultado


def calculo_promedio(lista_valores):
    """
    Calcula el promedio aritmético de una lista de números.

    Parámetros:
        lista_valores: Lista de hasta 10 números.

    Retorna:
        Código de estado y promedio calculado.
    """

    # Validación de la cantidad de elementos.
    if len(lista_valores) > 10:
        return -90, None

    # Validación de lista vacía.
    if len(lista_valores) == 0:
        return -80, None

    # Validación de los elementos de la lista.
    for valor in lista_valores:
        if type(valor) not in (int, float):
            return -80, None

    # Cálculo del promedio aritmético.
    resultado = sum(lista_valores) / len(lista_valores)

    return 0, resultado
