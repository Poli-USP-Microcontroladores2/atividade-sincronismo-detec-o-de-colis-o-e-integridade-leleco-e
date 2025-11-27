#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/random/random.h>
#include <zephyr/logging/log.h>
#include <string.h>

#define LED_VERDE DT_ALIAS(led0)  // LED verde
#define LED_AZUL DT_ALIAS(led1)  // LED azul
#define LED_VERMELHO DT_ALIAS(led2)  // LED vermelho
#define PORTA_A DT_NODELABEL(gpioa)  // porta A
#define led_tx 12

static const struct gpio_dt_spec ledVerde = GPIO_DT_SPEC_GET(LED_VERDE, gpios);
static const struct gpio_dt_spec ledVermelho = GPIO_DT_SPEC_GET(LED_VERMELHO, gpios);
static const struct gpio_dt_spec ledAzul = GPIO_DT_SPEC_GET(LED_AZUL, gpios);
const struct device *portaA = DEVICE_DT_GET(PORTA_A);

LOG_MODULE_REGISTER(logs_uart, LOG_LEVEL_INF);

K_THREAD_STACK_DEFINE(stack_tx, 1024);
K_THREAD_STACK_DEFINE(stack_rx, 1024);

struct k_thread thread_tx;
struct k_thread thread_rx;

/* change this to any other UART peripheral if desired */
#define uart1ICE_NODE DT_NODELABEL(uart1)

const struct device *uart1 = DEVICE_DT_GET(uart1ICE_NODE);

void acender_led(int cor){
    switch(cor){
        case 1:
            gpio_pin_set_dt(&ledVerde, 1);
            gpio_pin_set_dt(&ledVermelho, 0);
            gpio_pin_set_dt(&ledAzul, 0);
            LOG_INF("LED verde\n");
            break;

        case 2:
            gpio_pin_set_dt(&ledVerde, 0);
            gpio_pin_set_dt(&ledVermelho, 1);
            gpio_pin_set_dt(&ledAzul, 0);
            LOG_INF("LED vermelho\n");
            break;

        case 3:
            gpio_pin_set_dt(&ledVerde, 0);
            gpio_pin_set_dt(&ledVermelho, 0);
            gpio_pin_set_dt(&ledAzul, 1);
            LOG_INF("LED azul\n");
            break;

        case 4:
            gpio_pin_set_dt(&ledVerde, 1);
            gpio_pin_set_dt(&ledVermelho, 1);
            gpio_pin_set_dt(&ledAzul, 0);
            LOG_INF("LED amarelo\n");
            break;

        case 5:
            gpio_pin_set_dt(&ledVerde, 1);
            gpio_pin_set_dt(&ledVermelho, 0);
            gpio_pin_set_dt(&ledAzul, 1);
            LOG_INF("LED ciano\n");
            break;

        case 6:
            gpio_pin_set_dt(&ledVerde, 0);
            gpio_pin_set_dt(&ledVermelho, 1);
            gpio_pin_set_dt(&ledAzul, 1);
            LOG_INF("LED magenta\n");
            break;

        case 7:
            gpio_pin_set_dt(&ledVerde, 1);
            gpio_pin_set_dt(&ledVermelho, 1);
            gpio_pin_set_dt(&ledAzul, 1);
            LOG_INF("LED branco\n");
        }
}

void transmissao(void *p1, void *p2, void *p3){
    while(1){
    uint64_t inicio, atual, duracao = 0;
    uint16_t cor_rand, sleep_rand = 0;
    inicio = k_uptime_get();

    gpio_pin_set_dt(&ledVerde, 0);
    gpio_pin_set_dt(&ledVermelho, 0);
    gpio_pin_set_dt(&ledAzul, 0);
    gpio_pin_set(portaA, led_tx, 1);

    k_msleep(200);

    LOG_INF("Inicio da transmissão\n");
        while(duracao < 4800){
            sleep_rand = sys_rand32_get() % 4600;
            if(sleep_rand < 460){
                sleep_rand = 460;
            }

            atual = k_uptime_get();
            duracao = atual - inicio;

            if(sleep_rand < (4800 - duracao)){
                cor_rand = (sys_rand32_get() % 6) + 1;
                LOG_INF("Numero: %d\n", cor_rand);
                LOG_INF("Tempo: %d\n", sleep_rand);
                //uart_poll_out_u16(uart1, cor_rand);
                //uart_poll_out_u16(uart1, sleep_rand);
                acender_led(cor_rand);
                k_busy_wait(sleep_rand*1000);
            }
            atual = k_uptime_get();
            duracao = atual - inicio;
        }
        k_busy_wait(200*1000);
        LOG_INF("Fim da transmissao\n");
        gpio_pin_set_dt(&ledVerde, 0);
        gpio_pin_set_dt(&ledVermelho, 0);
        gpio_pin_set_dt(&ledAzul, 0);
        gpio_pin_set(portaA, led_tx, 0);
        k_msleep(5000);
    }
}

void recepcao(void *p1, void *p2, void *p3){
    while(1){
        uint16_t sleep = 0, cor = 0, rx_buf[2] = {0};
        uint64_t inicio, atual, duracao = 0;
        gpio_pin_set_dt(&ledVerde, 0);
        gpio_pin_set_dt(&ledVermelho, 0);
        gpio_pin_set_dt(&ledAzul, 0);
        gpio_pin_set(portaA, led_tx, 0);
        inicio = k_uptime_get();
        k_msleep(200);
        LOG_INF("Inicio da recepcao\n");
       while(duracao < 4900){
            int filled = 0;
            while (filled < 2) {
                int ret = uart_poll_in_u16(uart1, &rx_buf[filled]);
                if (ret >= 0) {
                    filled++;
                } else {
                    k_msleep(1);
                }
                atual = k_uptime_get();
                duracao = atual - inicio;
                if(duracao > 4900){
                    LOG_ERR("Não houveram mensagens lidas!");
                    break;
                }
            }
            if(rx_buf[0] < rx_buf[1]){
                cor = rx_buf[0];
                sleep = rx_buf[1];
            } else {
                cor = rx_buf[1];
                sleep = rx_buf[0];
            }
            LOG_INF("Numero: %d\n", cor);
            LOG_INF("Tempo: %d\n", sleep);
            k_msleep(200);
            acender_led(cor);
            k_msleep(sleep);
            atual = k_uptime_get();
            duracao = atual - inicio;
        }
        LOG_INF("Fim da recepcao\n");    
    }
}


int main(void)
{

    if(!device_is_ready(portaA)){
        LOG_ERR("Porta A nao encontrada");
        return 0;
    }

    // Ativa a porta A como input
    gpio_pin_configure(portaA, led_tx, GPIO_OUTPUT_INACTIVE | GPIO_PULL_DOWN);

    // Ativa os LEDS como output inativo (ativa os LEDS em estado desligado)
    gpio_pin_configure_dt(&ledVerde, GPIO_OUTPUT_INACTIVE);
    gpio_pin_configure_dt(&ledVermelho, GPIO_OUTPUT_INACTIVE);
    gpio_pin_configure_dt(&ledAzul, GPIO_OUTPUT_INACTIVE);

    if (!device_is_ready(uart1)) {
		LOG_ERR("UART device not found!");
		return 0;
	}

    k_thread_create(&thread_tx, stack_tx, K_THREAD_STACK_SIZEOF(stack_tx), transmissao, NULL, NULL, NULL, 5, 0, K_NO_WAIT);
    k_thread_create(&thread_rx, stack_rx, K_THREAD_STACK_SIZEOF(stack_rx), recepcao, NULL, NULL, NULL, 6, 0, K_NO_WAIT);

	return 0;
}