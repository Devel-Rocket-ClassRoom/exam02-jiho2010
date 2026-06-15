#pragma once

/// <summary>
/// Min ~ Max 사이의 랜덤한 값을 리턴하는 함수
/// </summary>
/// <param name="Min">랜덤의 최소값(포함)</param> 
/// <param name="Max">랜덤의 최대값(포함)</param>
/// <returns>Min ~ Max 사이의 랜덤한 값</returns>
int GetRandomRange(int Min, int Max);

/// <summary>
/// 100 중 percent안에 들었는지 참/거짓을 리턴하는 함수
/// </summary>
/// <param name="Min">원하는 퍼센트 값</param>
/// <returns>퍼센트 안에 들었는지 참/거짓</returns>
bool GetRandomPercent(int Percent);
