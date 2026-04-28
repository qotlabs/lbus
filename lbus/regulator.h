// SPDX-License-Identifier: LGPL-3.0-or-later
// SPDX-FileCopyrightText: Copyright (c) 2019-2026 Quantum Optical Technologies Laboratories
// SPDX-FileContributor: Gleb Struchalin <struchalin.gleb@physics.msu.ru>

#pragma once

#include <lbus/device.h>
#include <lbus/json_fwd.h>

namespace lbus
{

class Regulator: public Device
{
public:
#pragma pack(1)
	struct Settings // Page 0, offset 0x00U
	{
		uint8_t led;				///< LED on/off (bit 0).
		union
		{
			uint8_t behavior;		///< Behavior control.
			struct
			{
				uint8_t dds						: 1; ///< Enable DDS.
				uint8_t	externalManualSynchro	: 1; ///< Enable external synchronization input.
				uint8_t analogInput				: 1; ///< Enable analog input.
				uint8_t invertOutput			: 1; ///< Invert output signal.
			};
		};
		uint32_t amplifier;			///< Amplifier coefficient.
		uint32_t integrator;		///< Integral coefficient.
		uint32_t differentiator;	///< Differential coefficient.
		uint32_t filter;			///< Filter coefficient.

        void toJson(PropertyTree &tree) const;

        void fromJson(const PropertyTree &tree);
	};

	struct Status // Page 0, offset 0x100U
	{
		uint32_t processInput;	///< Input to the regulated process.
		uint32_t actualOutput;	///< Actual output from the regulated process.
	};

	/**
	 * @brief Sequence of events that control output signal.
	 *
	 * The sequence can hold up to 8 events. Event timinings are set by
	 * `timeInterval` array. Arrays `ddsSwitch`, `rampSwitch`, `memory`,
	 * `phaseShift` hold indeces of time intervals, when the corresponding
	 * event happens. All the indeces start from 1, zero is ignored, i.e.
	 * do nothing. The indeces should be stored in increasing order with
	 * zero padding on the right, e.g., {2, 4, 7, 8, 0, 0, 0, 0}.
	 */
	struct Sequence // Page 1, offset 0x00U
	{
		/**
		 * @brief Time intervals (* 20 ns) for different events in the sequence.
		 */
		uint32_t timeInterval[8] = {};

		/**
		 * @brief Enable or disable DDS output (depending on the setting
		 * `invertOutput`).
		 *
		 * DDS is enabled if `ddsSwitch ^ Settings::invertOutput == false`.
		 * So, when `invertOutput == false`, the parameter `ddsSwitch` actually
		 * disables the DDS.
		 *
		 * @see Regulator::Settings::invertOutput
		 */
		uint8_t ddsSwitch[8] = {};

		/**
		 * @brief Apply amplitude ramp to the output signal in the given time
		 * intervals.
		 */
		uint8_t rampSwitch[8] = {};

		/**
		 * @brief Use manual input value instead of memorized value from
		 * the previous regulated interval.
		 *
		 * @see setManualInput
		 */
		uint8_t memory[8] = {};

		/**
		 * @brief Apply phase shift by 180 degrees to the signal in the given
		 * time intervals.
		 */
		uint8_t phaseShift[8] = {};

		/**
		 * @brief Ramp decrement speed.
		 * @see rampSwitch
		 */
		uint32_t rampDecrement = 1;

		/**
		 * @brief Ramp increment speed.
		 * @see rampSwitch
		 */
		uint32_t rampIncrement = 1;

		/**
		 * @brief Check whether interval indeces are valid.
		 * @param indeces - array of indeces to check.
		 * @return `true` if indeces are valid, `false` otherwise.
		 *
		 * Indeces are valid if they are sorted in strictly increasing order,
		 * all values are from the range [1, 8] with possible zero padding on
		 * the right side. Examples of valid indeces are:
		 * {4, 6, 7, 8, 0, 0, 0, 0},
		 * {1, 2, 3, 4, 5, 6, 7, 8},
		 * {0, 0, 0, 0, 0, 0, 0, 0}.
		 *
		 * _Invalid_ indeces:
		 * {2, 3, 3, 8, 0, 0, 0, 0},
		 * {2, 3, 1, 7, 8, 0, 0, 0},
		 * {0, 1, 2, 3, 4, 0, 0, 0},
		 * {1, 2, 3, 4, 0, 0, 7, 0}.
		 */
		static bool isValid(const uint8_t indeces[8]) noexcept;

		/**
		 * @brief Check whether this sequence is valid.
		 * @return `true` if all fields are valid, `false` otherwise.
		 */
		bool isValid() const noexcept;

        void toJson(PropertyTree &tree) const;

        void fromJson(const PropertyTree &tree);
	};
#pragma pack()

	enum Mode: uint8_t
	{
		manual = 0,	///< Turn off regulator, only manual input is relevant.
		normal = 1, ///< Turn on regulator, target output is relevant.
	};

	enum RampLimitType: uint8_t
	{
		upper = 0, ///< Upper ramp limit.
		lower = 1, ///< Lower ramp limit.
	};

	using Signal = uint32_t;

	using Device::Device;

	std::set<PID> getAllowedPids() const override { return {12}; }

	void readSettings(Settings &s) const { read(&s, 0, 0x00U); }
	Settings readSettings() const { Settings s; readSettings(s); return s; }
	void writeSettings(const Settings &s) { write(&s, 0, 0x00U); }

	void getStatus(Status &s) const { read(&s, 0, 0x100U); }
	Status getStatus() const { Status s; getStatus(s); return s; }

	Mode getMode() const;
	void setMode(Mode mode);

	/// Return specified value of regulator output in manual mode.
	Signal getManualInput() const;

	/// Specify value of regulator output in manual mode.
	void setManualInput(Signal input);

	/// Return target value from the regulated process, e.g., detector signal.
	Signal getTargetOutput() const;

	/// Set target output from the regulated process.
	void setTargetOutput(Signal output);

	/// Get DDS frequency in Hertz.
	uint32_t getDdsFrequency() const;

	/// Set DDS frequency in Hertz.
	void setDdsFrequency(uint32_t Hz);

	RampLimitType getRampLimitType() const;
	void setRampLimitType(RampLimitType l);

	void readSequence(Sequence &s) const { read(&s, 1, 0x00U); }
	Sequence readSequence() const { Sequence s; readSequence(s); return s; }
	void writeSequence(const Sequence &s);

	uint32_t getSeqTimeInterval(unsigned interval) const;
	void setSeqTimeInterval(unsigned interval, uint32_t time);

	void getSeqTimeInterval(uint32_t timeInterval[8]) const;
	void setSeqTimeInterval(const uint32_t timeInterval[8]);

	void getSeqDdsSwitch(uint8_t ddsSwitch[8]) const;
	void setSeqDdsSwitch(const uint8_t ddsSwitch[8]);

	void getSeqRampSwitch(uint8_t rampSwitch[8]) const;
	void setSeqRampSwitch(const uint8_t rampSwitch[8]);

	void getSeqMemory(uint8_t memory[8]) const;
	void setSeqMemory(const uint8_t memory[8]);

	void getSeqPhaseShift(uint8_t phaseShift[8]) const;
	void setSeqPhaseShift(const uint8_t phaseShift[8]);

    /**
     * @copydoc Device::toJson
     */
    void toJson(PropertyTree &tree) const override;

    /**
     * @copydoc Device::fromJson
     */
    void fromJson(const PropertyTree &tree) override;
};

} // namespace lbus
