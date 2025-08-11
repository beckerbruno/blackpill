#include <stm32f4xx_conf.h>
#include <hal.h>
#include <usart.h>
#include <libc.h>
#include <coos.h>

/* application tasks */
void *t0(void *arg);
void *t1(void *arg);
void *t2(void *arg);
void *t3(void *arg);
void *t4(void *arg);

void *t0(void *arg)
{
	printf("tid: %d\n", task_id());
		
	/* toggle board LED to show progress and wait for 100ms */
	/* there is no need for LED toggle or delay in a real application */
	GPIO_ToggleBits(GPIOC, GPIO_Pin_13);
	delay_ms(100);
		
	return 0;
}

void *t1(void *arg)
{
	static int val = 0;
	static struct message_s msg1, msg2;
	static char str[50];
	struct message_s *pmsg;
	
	printf("tid: %d\n", task_id());
	
	if (task_mq_items() == 0)
		if (val > 0) return 0;

	printf("task 1 enters...\n");
	
	if (task_mq_items())
		task_mq_dequeue();

	pmsg = &msg1;
	pmsg->data = (void *)(size_t)val;
	task_mq_enqueue(t2, pmsg);
	pmsg = &msg2;
	sprintf(str, "hello %d from t1...", val++);
	pmsg->data = (void *)&str;
	task_mq_enqueue(t3, pmsg);

	return 0;
}

void *t2(void *arg)
{
	static struct message_s msg1;
	static int val = 200;
	struct message_s *msg;
	
	printf("tid: %d\n", task_id());
	
	if (task_mq_items() > 0) {
		printf("task 2 enters...\n");

		msg = task_mq_dequeue();
		printf("message %d\n", (int)(size_t)msg->data);
		msg = &msg1;
		msg->data = (void *)(size_t)val++;
		task_mq_enqueue(t4, msg);
	}
	
	return 0;
}

void *t3(void *arg)
{
	static struct message_s msg1;
	static int val = 300;
	struct message_s *msg;
	
	printf("tid: %d\n", task_id());
	
	if (task_mq_items() > 0) {
		printf("task 3 enters...\n");
		
		msg = task_mq_dequeue();
		printf("message: %s\n", (char *)msg->data);
		msg = &msg1;
		msg->data = (void *)(size_t)val++;
		task_mq_enqueue(t4, msg);
	}
	
	return 0;
}

void *t4(void *arg)
{
	struct message_s *msg1, *msg2;
	static struct message_s dummy;
	
	printf("tid: %d\n", task_id());
	
	if (task_mq_items() > 1) {
		printf("task 4 enters...\n");

		msg1 = task_mq_dequeue();
		msg2 = task_mq_dequeue();
		printf("messages: %d %d\n", (int)(size_t)msg1->data, (int)(size_t)msg2->data);
		
		task_mq_enqueue(t1, &dummy);
	}
	
	return 0;
}

int main(void)
{
	struct task_s tasks[MAX_TASKS] = { 0 };
	struct task_s *ptasks = tasks;
	GPIO_InitTypeDef GPIO_InitStructure;

	/* GPIOC Peripheral clock enable. */
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);

	/* configure board LED as output */
	GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
	/* configure serial port */
	uart_init(USART_PORT, 115200, 0);

	/* setup CoOS and tasks */
	task_pinit(ptasks);
	task_add(ptasks, t0, 255);
	task_add(ptasks, t1, 30);
	task_add(ptasks, t2, 50);
	task_add(ptasks, t3, 30);
	task_add(ptasks, t4, 60);

	while (1) {
		task_schedule(ptasks);
	}
	
	/* never reached */
	return 0;
}
