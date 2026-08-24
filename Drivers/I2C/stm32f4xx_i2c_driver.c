/*
 * stm32f446xx_i2c_driver.c
 *
 *  Created on: Aug 16, 2026
 *      Author: Aryan
 */

#include "stm32f4xx_i2c_driver.h"

#include <stddef.h>

#include <stm32f4xx_rcc_driver.h>


/*
 * Private function declarations
 */
static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx);
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);

static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle);
static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle);



/*
 * @fn             - I2C_GenerateStartCondition
 *
 * @brief          - Generates START condition on the I2C bus
 *
 * @param[in]      - Base address of the I2C peripheral
 *
 * @return         - None
 */
static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_START);
}


/*
 * @fn             - I2C_ExecuteAddressPhaseWrite
 *
 * @brief          - Sends slave address with WRITE bit
 *
 * @param[in]      - Base address of the I2C peripheral
 * @param[in]      - Slave address
 *
 * @return         - None
 */
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
	SlaveAddr = SlaveAddr << 1;
	SlaveAddr &= ~(1U);

	pI2Cx->DR = SlaveAddr;
}


/*
 * @fn             - I2C_ExecuteAddressPhaseRead
 *
 * @brief          - Sends slave address with READ bit
 *
 * @param[in]      - Base address of the I2C peripheral
 * @param[in]      - Slave address
 *
 * @return         - None
 */
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
	SlaveAddr = SlaveAddr << 1;
	SlaveAddr |= 1U;

	pI2Cx->DR = SlaveAddr;
}


/*
 * @fn             - I2C_ClearADDRFlag
 *
 * @brief          - Clears ADDR flag by reading SR1 followed by SR2
 *
 * @param[in]      - I2C handle
 *
 * @return         - None
 */
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle)
{
	uint32_t dummy_read;

	dummy_read = pI2CHandle->pI2Cx->SR1;
	dummy_read = pI2CHandle->pI2Cx->SR2;

	(void)dummy_read;
}


/*
 * @fn             - I2C_GenerateStopCondition
 *
 * @brief          - Generates STOP condition on the I2C bus
 *
 * @param[in]      - Base address of the I2C peripheral
 *
 * @return         - None
 */
void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
}


/*
 * @fn             - I2C_SlaveEnableDisableCallbackEvents
 *
 * @brief          - Enables or disables I2C interrupt events
 *
 * @param[in]      - Base address of the I2C peripheral
 * @param[in]      - ENABLE or DISABLE
 *
 * @return         - None
 */
void I2C_SlaveEnableDisableCallbackEvents(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if (EnorDi == ENABLE)
	{
		pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);
		pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);
		pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
	}
	else
	{
		pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);
		pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);
		pI2Cx->CR2 &= ~(1 << I2C_CR2_ITERREN);
	}
}


/*
 * @fn             - I2C_PeripheralControl
 *
 * @brief          - Enables or disables the I2C peripheral
 *
 * @param[in]      - Base address of the I2C peripheral
 * @param[in]      - ENABLE or DISABLE
 *
 * @return         - None
 */
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnOrDi)
{
	if (EnOrDi == ENABLE)
	{
		pI2Cx->CR1 |= (1 << I2C_CR1_PE);
	}
	else
	{
		pI2Cx->CR1 &= ~(1 << I2C_CR1_PE);
	}
}


/*
 * @fn             - I2C_PeriClockControl
 *
 * @brief          - Enables or disables peripheral clock for I2C
 *
 * @param[in]      - Base address of the I2C peripheral
 * @param[in]      - ENABLE or DISABLE
 *
 * @return         - None
 */
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if (EnorDi == ENABLE)
	{
		if (pI2Cx == I2C1)
		{
			I2C1_PCLK_EN();
		}
		else if (pI2Cx == I2C2)
		{
			I2C2_PCLK_EN();
		}
		else if (pI2Cx == I2C3)
		{
			I2C3_PCLK_EN();
		}
	}
	else
	{
		if (pI2Cx == I2C1)
		{
			I2C1_PCLK_DI();
		}
		else if (pI2Cx == I2C2)
		{
			I2C2_PCLK_DI();
		}
		else if (pI2Cx == I2C3)
		{
			I2C3_PCLK_DI();
		}
	}
}


/*
 * @fn             - I2C_Init
 *
 * @brief          - Initializes the I2C peripheral
 *
 * @param[in]      - I2C handle
 *
 * @return         - None
 */
void I2C_Init(I2C_Handle_t *pI2CHandle)
{
	uint32_t tempreg = 0;
	uint32_t ccr_value = 0;

	/*
	 * Enable clock for I2Cx peripheral
	 */
	I2C_PeriClockControl(pI2CHandle->pI2Cx, ENABLE);

	/*
	 * Make sure I2C peripheral is disabled during configuration
	 */
	I2C_PeripheralControl(pI2CHandle->pI2Cx, DISABLE);

	/*
	 * Configure ACK control
	 */
	pI2CHandle->pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
	pI2CHandle->pI2Cx->CR1 |= (pI2CHandle->I2C_Config.I2C_AckControl << I2C_CR1_ACK);

	/*
	 * Configure FREQ field of CR2
	 *
	 * FREQ = APB1 clock frequency in MHz
	 */
	tempreg = RCC_GetPCLK1Value() / 1000000U;
	pI2CHandle->pI2Cx->CR2 = (tempreg & 0x3F);

	/*
	 * Configure device own address
	 *
	 * Bit 14 must be kept at 1.
	 */
	tempreg = 0;

	tempreg |= pI2CHandle->I2C_Config.I2C_DeviceAddress << 1;
	tempreg |= (1 << 14);

	pI2CHandle->pI2Cx->OAR1 = tempreg;

	/*
	 * Configure CCR
	 */
	tempreg = 0;

	if (pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
	{
		/*
		 * Standard mode
		 *
		 * CCR = Fpclk1 / (2 * Fscl)
		 */
		ccr_value = RCC_GetPCLK1Value() / (2U * pI2CHandle->I2C_Config.I2C_SCLSpeed);

		tempreg |= (ccr_value & 0xFFF);
	}
	else
	{
		/*
		 * Fast mode
		 */
		tempreg |= (1 << I2C_CCR_FS);
		tempreg |= (pI2CHandle->I2C_Config.I2C_FMDutyCycle << I2C_CCR_DUTY);

		if (pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_DUTY_2)
		{
			/*
			 * Duty cycle = 2
			 *
			 * CCR = Fpclk1 / (3 * Fscl)
			 */
			ccr_value = RCC_GetPCLK1Value() / (3U * pI2CHandle->I2C_Config.I2C_SCLSpeed);
		}
		else
		{
			/*
			 * Duty cycle = 16/9
			 *
			 * CCR = Fpclk1 / (25 * Fscl)
			 */
			ccr_value = RCC_GetPCLK1Value() / (25U * pI2CHandle->I2C_Config.I2C_SCLSpeed);
		}

		tempreg |= (ccr_value & 0xFFF);
	}

	pI2CHandle->pI2Cx->CCR = tempreg;

	/*
	 * Configure TRISE
	 */
	tempreg = 0;

	if (pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
	{
		/*
		 * Standard mode
		 *
		 * Maximum rise time = 1000 ns
		 */
		tempreg = (RCC_GetPCLK1Value() / 1000000U) + 1U;
	}
	else
	{
		/*
		 * Fast mode
		 *
		 * Maximum rise time = 300 ns
		 */
		tempreg = ((RCC_GetPCLK1Value() * 300U) / 1000000000U) + 1U;
	}

	pI2CHandle->pI2Cx->TRISE = (tempreg & 0x3F);

	/*
	 * Initialize driver state
	 */
	pI2CHandle->TxRxState = I2C_READY;
	pI2CHandle->pTxBuffer = NULL;
	pI2CHandle->pRxBuffer = NULL;
	pI2CHandle->TxLen = 0;
	pI2CHandle->RxLen = 0;
	pI2CHandle->RxSize = 0;
	pI2CHandle->DevAddr = 0;
	pI2CHandle->Sr = 0;

	/*
	 * Enable I2C peripheral after configuration
	 */
	I2C_PeripheralControl(pI2CHandle->pI2Cx, ENABLE);
}


/*
 * @fn             - I2C_DeInit
 *
 * @brief          - Resets the I2C peripheral and disables its clock
 *
 * @param[in]      - Base address of the I2C peripheral
 *
 * @return         - None
 */
void I2C_DeInit(I2C_RegDef_t *pI2Cx)
{
	if (pI2Cx == I2C1)
	{
		RCC->APB1RSTR |= (1 << 21);
		RCC->APB1RSTR &= ~(1 << 21);
	}
	else if (pI2Cx == I2C2)
	{
		RCC->APB1RSTR |= (1 << 22);
		RCC->APB1RSTR &= ~(1 << 22);
	}
	else if (pI2Cx == I2C3)
	{
		RCC->APB1RSTR |= (1 << 23);
		RCC->APB1RSTR &= ~(1 << 23);
	}
}


/*
 * @fn             - I2C_GetFlagStatus
 *
 * @brief          - Returns the status of a given I2C flag
 *
 * @param[in]      - Base address of the I2C peripheral
 * @param[in]      - Flag to check
 *
 * @return         - SET or RESET
 */
uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName)
{
	if (pI2Cx->SR1 & FlagName)
	{
		return SET;
	}

	return RESET;
}


void I2C_ManageAcking(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if (EnorDi == I2C_ACK_ENABLE)
	{
		pI2Cx->CR1 |= (1 << I2C_CR1_ACK);
	}
	else
	{
		pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
	}
}


void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr)
{
	/*
	 * 1. Generate START condition
	 */
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	/*
	 * 2. Wait until START condition is generated
	 *    SB = 1
	 */
	while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB));


	/*
	 * 3. Send slave address with WRITE bit
	 */
	I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx, SlaveAddr);


	/*
	 * 4. Wait until address phase is completed
	 *    ADDR = 1
	 */
	while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));


	/*
	 * 5. Clear ADDR flag
	 *    by reading SR1 followed by SR2
	 */
	I2C_ClearADDRFlag(pI2CHandle);


	/*
	 * 6. Send data
	 */
	while (Len > 0)
	{
		/*
		 * Wait until data register is empty
		 */
		while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE));

		/*
		 * Write data into DR
		 */
		pI2CHandle->pI2Cx->DR = *pTxBuffer;

		/*
		 * Move to next byte
		 */
		pTxBuffer++;

		/*
		 * Decrement remaining length
		 */
		Len--;
	}


	/*
	 * 7. Wait until the final byte has completely
	 *    finished transmission.
	 *
	 *    TXE = 1
	 *    BTF = 1
	 */
	while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE));

	while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF));


	/*
	 * 8. Generate STOP condition if this is not
	 *    a repeated START transaction.
	 */
	if (Sr == I2C_DISABLE_SR)
	{
		I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
	}
}


void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr)
{
	/*
	 * 1. Generate START condition
	 */
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	/*
	 * 2. Wait until START condition is generated
	 */
	while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB));


	/*
	 * 3. Send slave address with READ bit
	 */
	I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, SlaveAddr);


	/*
	 * 4. Wait until address phase is completed
	 */
	while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));


	/*
	 * 5. Single-byte reception
	 */
	if (Len == 1)
	{
		/*
		 * Disable ACK.
		 * The next byte received will be NACKed.
		 */
		I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_DISABLE);

		/*
		 * Clear ADDR flag.
		 */
		I2C_ClearADDRFlag(pI2CHandle);

		/*
		 * Wait until byte is received.
		 */
		while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

		/*
		 * Generate STOP before reading the final byte.
		 */
		if (Sr == I2C_DISABLE_SR)
		{
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
		}

		/*
		 * Read received byte.
		 */
		*pRxBuffer = pI2CHandle->pI2Cx->DR;
	}


	/*
	 * 6. Two-byte reception
	 */
	if (Len == 2)
	{
		/*
		 * Disable ACK.
		 */
		I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_DISABLE);

		/*
		 * Clear ADDR flag.
		 */
		I2C_ClearADDRFlag(pI2CHandle);

		/*
		 * Wait until both bytes are available.
		 *
		 * BTF = 1 means:
		 * byte 1 is in DR
		 * byte 2 is in shift register
		 */
		while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF));

		/*
		 * Generate STOP while SCL is stretched.
		 */
		if (Sr == I2C_DISABLE_SR)
		{
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
		}

		/*
		 * Read first byte.
		 */
		*pRxBuffer = pI2CHandle->pI2Cx->DR;
		pRxBuffer++;

		/*
		 * Read second byte.
		 */
		*pRxBuffer = pI2CHandle->pI2Cx->DR;
	}


	/*
	 * 7. Reception of more than two bytes
	 */
	if (Len > 2)
	{
		/*
		 * Clear ADDR flag.
		 */
		I2C_ClearADDRFlag(pI2CHandle);

		/*
		 * Receive bytes until only the final two bytes remain.
		 */
		while (Len > 2)
		{
			/*
			 * Wait until data is available.
			 */
			while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

			/*
			 * Read received byte.
			 */
			*pRxBuffer = pI2CHandle->pI2Cx->DR;

			/*
			 * Move to next buffer location.
			 */
			pRxBuffer++;

			/*
			 * One byte consumed.
			 */
			Len--;
		}


		/*
		 * At this point exactly two bytes remain.
		 *
		 * We must wait for BTF:
		 *
		 * DR             Shift register
		 * ──             ──────────────
		 * N-2            N-1
		 */
		while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF));


		/*
		 * Disable ACK before reading N-2.
		 */
		I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_DISABLE);


		/*
		 * Read N-2.
		 */
		*pRxBuffer = pI2CHandle->pI2Cx->DR;
		pRxBuffer++;


		/*
		 * Now:
		 *
		 * DR             Shift register
		 * ──             ──────────────
		 * N-1            N
		 *
		 * Wait until BTF is set again.
		 */
		while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF));


		/*
		 * Generate STOP before reading the final two bytes.
		 */
		if (Sr == I2C_DISABLE_SR)
		{
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
		}


		/*
		 * Read N-1.
		 */
		*pRxBuffer = pI2CHandle->pI2Cx->DR;
		pRxBuffer++;


		/*
		 * Read N.
		 */
		*pRxBuffer = pI2CHandle->pI2Cx->DR;
	}


	/*
	 * 8. Re-enable ACK if it was enabled in configuration.
	 */
	if (pI2CHandle->I2C_Config.I2C_AckControl == I2C_ACK_ENABLE)
	{
		I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_ENABLE);
	}
}


/*********************************************************************
 * @fn             - I2C_IRQInterruptConfig
 *
 * @brief          - Configures I2C interrupt in NVIC
 *
 * @param[in]      - IRQNumber
 * @param[in]      - ENABLE or DISABLE
 *
 * @return         - None
 *
 * @Note           -
 *
 *********************************************************************/
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
	if (EnorDi == ENABLE)
	{
		if (IRQNumber <= 31)
		{
			/*
			 * IRQ 0 to 31
			 * NVIC ISER0
			 */
			*NVIC_ISER0 |= (1 << IRQNumber);
		}
		else if (IRQNumber > 31 && IRQNumber < 64)
		{
			/*
			 * IRQ 32 to 63
			 * NVIC ISER1
			 */
			*NVIC_ISER1 |= (1 << (IRQNumber % 32));
		}
		else if (IRQNumber >= 64 && IRQNumber < 96)
		{
			/*
			 * IRQ 64 to 95
			 * NVIC ISER2
			 */
			*NVIC_ISER2 |= (1 << (IRQNumber % 32));
		}
	}
	else
	{
		if (IRQNumber <= 31)
		{
			/*
			 * IRQ 0 to 31
			 * NVIC ICER0
			 */
			*NVIC_ICER0 |= (1 << IRQNumber);
		}
		else if (IRQNumber > 31 && IRQNumber < 64)
		{
			/*
			 * IRQ 32 to 63
			 * NVIC ICER1
			 */
			*NVIC_ICER1 |= (1 << (IRQNumber % 32));
		}
		else if (IRQNumber >= 64 && IRQNumber < 96)
		{
			/*
			 * IRQ 64 to 95
			 * NVIC ICER2
			 */
			*NVIC_ICER2 |= (1 << (IRQNumber % 32));
		}
	}
}


/*********************************************************************
 * @fn             - I2C_IRQPriorityConfig
 *
 * @brief          - Configures I2C interrupt priority in NVIC
 *
 * @param[in]      - IRQNumber
 * @param[in]      - IRQPriority
 *
 * @return         - None
 *
 * @Note           -
 *
 *********************************************************************/
void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;

	uint8_t shift_amount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);

	/*
	 * Clear existing priority bits
	 */
	*(NVIC_PR_BASE_ADDR + iprx) &= ~(0xFF << shift_amount);

	/*
	 * Set new priority
	 */
	*(NVIC_PR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}


/*********************************************************************
 * @fn             - I2C_MasterSendDataIT
 *
 * @brief          - Sends data from master using interrupt mode
 *
 * @param[in]      - I2C handle
 * @param[in]      - Pointer to Tx buffer
 * @param[in]      - Length of data to transmit
 * @param[in]      - Slave address
 * @param[in]      - Repeated start control
 *
 * @return         - Previous communication state
 *
 * @Note           -
 *
 *********************************************************************/
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr)
{
	uint8_t busystate = pI2CHandle->TxRxState;

	if ((busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		/*
		 * Save application buffer address
		 */
		pI2CHandle->pTxBuffer = pTxBuffer;

		/*
		 * Save transmission length
		 */
		pI2CHandle->TxLen = Len;

		/*
		 * Set communication state
		 */
		pI2CHandle->TxRxState = I2C_BUSY_IN_TX;

		/*
		 * Save slave address
		 */
		pI2CHandle->DevAddr = SlaveAddr;

		/*
		 * Save repeated START information
		 */
		pI2CHandle->Sr = Sr;

		/*
		 * Generate START condition
		 */
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		/*
		 * Enable I2C buffer interrupt
		 *
		 * ITBUFEN:
		 * Enables TXE/RXNE interrupts
		 */
		pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);

		/*
		 * Enable I2C event interrupt
		 *
		 * ITEVTEN:
		 * Enables event interrupts such as:
		 * SB, ADDR, BTF, STOPF, etc.
		 */
		pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);

		/*
		 * Enable I2C error interrupt
		 *
		 * ITERREN:
		 * Enables BERR, ARLO, AF, OVR, TIMEOUT, etc.
		 */
		pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
	}

	return busystate;
}



/*********************************************************************
 * @fn             - I2C_MasterReceiveDataIT
 *
 * @brief          - Receives data from master using interrupt mode
 *
 * @param[in]      - I2C handle
 * @param[in]      - Pointer to Rx buffer
 * @param[in]      - Length of data to receive
 * @param[in]      - Slave address
 * @param[in]      - Repeated start control
 *
 * @return         - Previous communication state
 *
 * @Note           -
 *
 *********************************************************************/
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr)
{
	uint8_t busystate = pI2CHandle->TxRxState;

	if ((busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pRxBuffer = pRxBuffer;
		pI2CHandle->RxLen = Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
		pI2CHandle->RxSize = Len;
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;

		/*
		 * Generate START condition
		 */
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		/*
		 * Enable buffer interrupt
		 */
		pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);

		/*
		 * Enable event interrupt
		 */
		pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);

		/*
		 * Enable error interrupt
		 */
		pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
	}

	return busystate;
}

static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle)
{
	if (pI2CHandle->TxLen > 0)
	{
		/*
		 * Load next byte into data register
		 */
		pI2CHandle->pI2Cx->DR = *(pI2CHandle->pTxBuffer);

		/*
		 * Decrement remaining length
		 */
		pI2CHandle->TxLen--;

		/*
		 * Move buffer pointer
		 */
		pI2CHandle->pTxBuffer++;
	}
}

static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle)
{
	/*
	 * One-byte reception
	 */
	if (pI2CHandle->RxSize == 1)
	{
		/*
		 * Read received byte
		 */
		*pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;

		pI2CHandle->RxLen--;
	}


	/*
	 * Multi-byte reception
	 */
	if (pI2CHandle->RxSize > 1)
	{
		/*
		 * When two bytes remain, disable ACK.
		 */
		if (pI2CHandle->RxLen == 2)
		{
			I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_DISABLE);
		}

		/*
		 * Read received byte
		 */
		*pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;

		/*
		 * Move buffer pointer
		 */
		pI2CHandle->pRxBuffer++;

		/*
		 * Decrement remaining length
		 */
		pI2CHandle->RxLen--;
	}


	/*
	 * Reception complete
	 */
	if (pI2CHandle->RxLen == 0)
	{
		/*
		 * Generate STOP condition if this is not
		 * a repeated START transaction.
		 */
		if (pI2CHandle->Sr == I2C_DISABLE_SR)
		{
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
		}

		/*
		 * Close reception
		 */
		I2C_CloseReceiveData(pI2CHandle);

		/*
		 * Notify application
		 */
		I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_RX_CMPLT);
	}
}


void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle)
{
	/*
	 * Disable buffer interrupt
	 */
	pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);

	/*
	 * Disable event interrupt
	 */
	pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);

	/*
	 * Driver is ready for next transaction
	 */
	pI2CHandle->TxRxState = I2C_READY;

	/*
	 * Clear Rx state
	 */
	pI2CHandle->pRxBuffer = NULL;
	pI2CHandle->RxLen = 0;
	pI2CHandle->RxSize = 0;

	/*
	 * Restore ACK configuration
	 */
	if (pI2CHandle->I2C_Config.I2C_AckControl == I2C_ACK_ENABLE)
	{
		I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_ENABLE);
	}
}

void I2C_SlaveSendData(I2C_RegDef_t *pI2Cx, uint8_t data)
{
	pI2Cx->DR = data;
}


uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2Cx)
{
	return (uint8_t)pI2Cx->DR;
}



void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)
{
	uint32_t temp1;
	uint32_t temp2;
	uint32_t temp3;
	uint32_t dummy_read;


	/*
	 * Check whether event interrupts are enabled
	 */
	temp1 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITEVTEN);

	/*
	 * Check whether buffer interrupts are enabled
	 */
	temp2 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITBUFEN);


	/*****************************************************************
	 * 1. SB event
	 *
	 * SB is generated only in master mode after START condition.
	 *****************************************************************/
	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_SB);

	if (temp1 && temp3)
	{
		/*
		 * Execute address phase depending on
		 * whether this is TX or RX.
		 */
		if (pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
		{
			I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx, pI2CHandle->DevAddr);
		}
		else if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
		{
			I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, pI2CHandle->DevAddr);
		}
	}


	/*****************************************************************
	 * 2. ADDR event
	 *****************************************************************/
	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_ADDR);

	if (temp1 && temp3)
	{
		I2C_ClearADDRFlag(pI2CHandle);
	}


	/*****************************************************************
	 * 3. BTF event
	 *****************************************************************/
	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_BTF);

	if (temp1 && temp3)
	{
		/*
		 * Master transmit mode
		 */
		if (pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
		{
			/*
			 * Make sure TXE is also set.
			 */
			if (pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE))
			{
				/*
				 * Both TXE and BTF are set.
				 *
				 * This means the final byte has been
				 * completely transmitted.
				 */
				if (pI2CHandle->TxLen == 0)
				{
					/*
					 * Generate STOP if this is not
					 * a repeated START transaction.
					 */
					if (pI2CHandle->Sr == I2C_DISABLE_SR)
					{
						I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
					}

					/*
					 * Close transmission.
					 */
					I2C_CloseSendData(pI2CHandle);

					/*
					 * Notify application.
					 */
					I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_TX_CMPLT);
				}
			}
		}

		/*
		 * Master receive mode
		 *
		 * RX reception is primarily handled through
		 * RXNE. BTF handling for the final bytes will
		 * be refined as part of the F446 receive state
		 * machine.
		 */
		else if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
		{
			/*
			 * Nothing here for the basic implementation.
			 */
		}
	}


	/*****************************************************************
	 * 4. STOPF event
	 *
	 * STOPF is applicable to slave mode.
	 *****************************************************************/
	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_STOPF);

	if (temp1 && temp3)
	{
		/*
		 * Clear STOPF:
		 *
		 * 1. Read SR1
		 * 2. Write CR1
		 */
		dummy_read = pI2CHandle->pI2Cx->SR1;
		(void)dummy_read;

		pI2CHandle->pI2Cx->CR1 = pI2CHandle->pI2Cx->CR1;

		/*
		 * Notify application.
		 */
		I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_STOP);
	}


	/*****************************************************************
	 * 5. TXE event
	 *****************************************************************/
	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE);

	if (temp1 && temp2 && temp3)
	{
		/*
		 * Check whether peripheral is in master mode.
		 */
		if (pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
		{
			/*
			 * Master transmitter
			 */
			if (pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
			{
				I2C_MasterHandleTXEInterrupt(pI2CHandle);
			}
		}
		else
		{
			/*
			 * Slave transmitter
			 */
			if (pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA))
			{
				I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_DATA_REQ);
			}
		}
	}


	/*****************************************************************
	 * 6. RXNE event
	 *****************************************************************/
	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_RXNE);

	if (temp1 && temp2 && temp3)
	{
		/*
		 * Check whether peripheral is in master mode.
		 */
		if (pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
		{
			/*
			 * Master receiver
			 */
			if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
			{
				I2C_MasterHandleRXNEInterrupt(pI2CHandle);
			}
		}
		else
		{
			/*
			 * Slave receiver
			 */
			if (!(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA)))
			{
				I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_DATA_RCV);
			}
		}
	}
}


/*********************************************************************
 * @fn             - I2C_ER_IRQHandling
 *
 * @brief          - Handles I2C error interrupts
 *
 * @param[in]      - I2C handle
 *
 * @return         - None
 *
 * @Note           -
 *
 *********************************************************************/
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle)
{
	uint32_t temp1;
	uint32_t temp2;


	/*
	 * Check whether error interrupts are enabled
	 */
	temp2 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITERREN);


	/*****************************************************************
	 * Bus error
	 *****************************************************************/
	temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_BERR);

	if (temp1 && temp2)
	{
		/*
		 * Clear BERR flag
		 */
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_BERR);

		/*
		 * Notify application
		 */
		I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_BERR);
	}


	/*****************************************************************
	 * Arbitration lost
	 *****************************************************************/
	temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_ARLO);

	if (temp1 && temp2)
	{
		/*
		 * Clear ARLO flag
		 */
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_ARLO);

		/*
		 * Notify application
		 */
		I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_ARLO);
	}


	/*****************************************************************
	 * Acknowledge failure
	 *****************************************************************/
	temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_AF);

	if (temp1 && temp2)
	{
		/*
		 * Clear AF flag
		 */
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_AF);

		/*
		 * Notify application
		 */
		I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_AF);
	}


	/*****************************************************************
	 * Overrun / underrun
	 *****************************************************************/
	temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_OVR);

	if (temp1 && temp2)
	{
		/*
		 * Clear OVR flag
		 */
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_OVR);

		/*
		 * Notify application
		 */
		I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_OVR);
	}


	/*****************************************************************
	 * Timeout
	 *****************************************************************/
	temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TIMEOUT);

	if (temp1 && temp2)
	{
		/*
		 * Clear TIMEOUT flag
		 */
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_TIMEOUT);

		/*
		 * Notify application
		 */
		I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_TIMEOUT);
	}
}

